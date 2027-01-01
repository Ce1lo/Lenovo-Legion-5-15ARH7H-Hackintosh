#!/bin/bash
# Auto-heals Intel AX210 Bluetooth (0x8087:0x0032) ONLY when genuinely wedged:
#   1. After S0ix wake (debug.s0ix.stat sleeps= incremented)
#   2. Runtime bluetoothd crash-loop / Watchdog abort / FoundBluetoothInterfaces false
#   3. Runtime Address: NULL / Firmware: v0 c0 / Chipset: BCM_4350C2 / hung SPBluetoothDataType
# Uses a strict timeout around system_profiler and a cooldown so healthy BT is never touched.
set -u

BT_RESET="/usr/local/bin/legion-bt-reset"
LOG="/var/log/ax210-bt-watch.log"
POLL_SEC=10
COOLDOWN_SEC=90
MAX_ATTEMPTS=2
LAST_RESET_EPOCH=0

ts() { date "+%Y-%m-%d %H:%M:%S"; }
now_epoch() { date "+%s"; }

log_msg() {
  echo "[$(ts)] $*" >> "$LOG"
}

get_sleeps() {
  /usr/sbin/sysctl -n debug.s0ix.stat 2>/dev/null | tr ' ' '\n' | awk -F= '/^sleeps=/{print $2; exit}'
}

# Returns:
#   0 = wedged (confirmed by bad controller info or timeout)
#   1 = healthy
#   2 = bluetoothd absent (transient during restart)
check_bt_state() {
  local info rc
  if ! /usr/bin/pgrep -x bluetoothd >/dev/null 2>&1; then
    return 2
  fi
  info="$(/usr/bin/python3 -c '
import subprocess, sys
try:
    p = subprocess.run(["/usr/sbin/system_profiler", "SPBluetoothDataType"],
                       capture_output=True, text=True, timeout=6)
    print("\n".join(p.stdout.splitlines()[:20]))
except subprocess.TimeoutExpired:
    sys.exit(124)
' 2>/dev/null)"
  rc=$?
  if (( rc == 124 )); then
    log_msg "WARN: system_profiler SPBluetoothDataType timed out (>6s)"
    return 0
  fi
  if grep -qE 'Address: NULL|Firmware Version: v0 c0|Chipset: BCM_4350C2' <<<"$info"; then
    return 0
  fi
  if grep -qE 'State: On|Address: [0-9A-Fa-f]{2}(:[0-9A-Fa-f]{2}){5}' <<<"$info"; then
    return 1
  fi
  # Controller section missing completely while bluetoothd is running
  return 0
}

recent_bt_watchdog_abort() {
  /usr/bin/log show --last 45s --style compact \
    --predicate '(process == "bluetoothd" AND (eventMessage CONTAINS "FoundBluetoothInterfaces() for deviceClass (224), idVendor = 0x8087, idProduct = 0x0032 returned false" OR eventMessage CONTAINS "Watchdog_Timer - Stack Mutex try lock failed"))' \
    2>/dev/null | grep -qE 'FoundBluetoothInterfaces|Watchdog_Timer'
}

recover_bt() {
  local reason="$1"
  local now attempt state
  now="$(now_epoch)"
  if (( now - LAST_RESET_EPOCH < COOLDOWN_SEC )); then
    log_msg "Skip recovery ($reason): cooldown active ($((COOLDOWN_SEC - (now - LAST_RESET_EPOCH)))s left)"
    return 0
  fi

  for attempt in $(seq 1 "$MAX_ATTEMPTS"); do
    sleep 3
    check_bt_state
    state=$?
    if (( state == 1 )); then
      log_msg "$reason: BT already healthy (no reset needed)."
      return 0
    fi
    log_msg "$reason attempt $attempt/$MAX_ATTEMPTS: BT wedged (state=$state) — running legion-bt-reset + restarting bluetoothd"
    LAST_RESET_EPOCH="$(now_epoch)"
    if [[ -x "$BT_RESET" ]]; then
      "$BT_RESET" >> "$LOG" 2>&1 || true
    fi
    sleep 2
    /usr/bin/killall -9 bluetoothd >> "$LOG" 2>&1 || true
    sleep 6
    check_bt_state
    state=$?
    if (( state == 1 )); then
      log_msg "$reason attempt $attempt: BT recovered OK!"
      return 0
    fi
  done
  log_msg "$reason: BT still wedged after $MAX_ATTEMPTS attempts (next retry after ${COOLDOWN_SEC}s cooldown)."
  return 1
}

last_sleeps="$(get_sleeps || echo 0)"
[[ "$last_sleeps" =~ ^[0-9]+$ ]] || last_sleeps=0
absent_streak=0
wedged_streak=0
log_msg "Started ax210-bt-watch v2 (initial sleeps=$last_sleeps, poll=${POLL_SEC}s, cooldown=${COOLDOWN_SEC}s)"

while true; do
  # 1. S0ix wake path
  cur_sleeps="$(get_sleeps || echo "$last_sleeps")"
  if [[ "$cur_sleeps" =~ ^[0-9]+$ ]] && (( cur_sleeps > last_sleeps )); then
    last_sleeps="$cur_sleeps"
    log_msg "Detected S0ix wake (sleeps=$cur_sleeps)"
    recover_bt "S0ix wake" || true
    absent_streak=0
    wedged_streak=0
    sleep "$POLL_SEC"
    continue
  fi

  # 2. Runtime watchdog (catch bluetoothd abort / missing controller / wedged AX210)
  check_bt_state
  st=$?
  if (( st == 1 )); then
    absent_streak=0
    wedged_streak=0
  elif (( st == 2 )); then
    absent_streak=$((absent_streak + 1))
    wedged_streak=0
    if (( absent_streak >= 2 )); then
      if recent_bt_watchdog_abort; then
        recover_bt "Runtime bluetoothd crash-loop" || true
      else
        log_msg "bluetoothd absent ${absent_streak} polls; checking/recovering"
        recover_bt "Runtime bluetoothd absent" || true
      fi
      absent_streak=0
    fi
  else
    wedged_streak=$((wedged_streak + 1))
    absent_streak=0
    if (( wedged_streak >= 2 )) || recent_bt_watchdog_abort; then
      recover_bt "Runtime AX210 wedged" || true
      wedged_streak=0
    fi
  fi

  sleep "$POLL_SEC"
done
