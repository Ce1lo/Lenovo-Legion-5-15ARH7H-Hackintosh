#!/bin/bash
# ALC257 (0x10EC0257 / 17AA:39E5) combo-jack fix daemon for Lenovo Legion 5 15ARH7H.
# Uses official AppleALC alc-verb so full 16-bit COEF values are preserved (unlike ALCPlugFix-Swift 1.5).
# Applies full CTIA wake-recovery sequence whenever headphones are plugged in (covers boot, S0ix wake, and replug).
set -u

VERB="/usr/local/bin/alc-verb"
[ -x "$VERB" ] || exit 1

rd() {
  local nid="$1" idx="$2"
  "$VERB" "$nid" 0x500 "$idx" >/dev/null 2>&1 || return 1
  "$VERB" "$nid" 0xc00 0x0 2>/dev/null | grep -oE '0x[0-9a-fA-F]+' | tail -n 1
}

wr() {
  local nid="$1" idx="$2" val="$3"
  "$VERB" "$nid" 0x500 "$idx" >/dev/null 2>&1 || return 1
  "$VERB" "$nid" 0x400 "$val" >/dev/null 2>&1 || return 1
}

upd() {
  # upd <nid> <idx> <clear_mask> <set_val>
  local nid="$1" idx="$2" cmask="$3" sval="$4"
  local cur new
  cur=$(rd "$nid" "$idx") || return 1
  [[ "$cur" =~ ^0x[0-9a-fA-F]+$ ]] || return 1
  new=$(printf "0x%04x" $(( (cur & ~cmask) | sval )))
  wr "$nid" "$idx" "$new" || return 1
}

rd_verb() {
  local nid="$1" v="$2"
  "$VERB" "$nid" "$v" 0x0 2>/dev/null | grep -oE '0x[0-9a-fA-F]+' | tail -n 1
}

apply_hp() {
  upd 0x20 0x63 0x0300 0x0000 || return 1
  # Force CTIA FSM transition so 0x20:0x46 recovers its 0x00f0 nibble after S0ix wake
  wr 0x20 0x45 0xd089 || return 1
  sleep 0.05
  wr 0x20 0x45 0xd489 || return 1
  wr 0x20 0x1b 0x0e6b || return 1
  wr 0x57 0x03 0x0da3 || return 1
  upd 0x57 0x04 0x0007 0x0004 || return 1
  "$VERB" 0x19 0x707 0x22 >/dev/null 2>&1 || return 1
  "$VERB" 0x21 0x707 0xc0 >/dev/null 2>&1 || return 1
  "$VERB" 0x21 0x70c 0x02 >/dev/null 2>&1 || return 1
  logger -t alc257-jackfix "Applied ALC257 CTIA wake-recovery (0x45=0xd089->0xd489, 0x1b=0x0e6b, 0x57:0x03=0x0da3, 0x19=0x22, 0x21=0xc0/0x02)"
}

# Wait for ALCUserClient to become ready at boot (up to 60s)
for _ in $(seq 1 30); do
  if rd_verb 0x21 0xf09 >/dev/null 2>&1; then
    break
  fi
  sleep 2
done

# Monitor jack presence (0x21 sense bit 31) and re-apply if reset by boot/wake/replug
while true; do
  sense=$(rd_verb 0x21 0xf09 || echo "")
  if [[ "$sense" =~ ^0x[0-9a-fA-F]+$ ]]; then
    if (( (sense & 0x80000000) != 0 )); then
      need_fix=0
      c45=$(rd 0x20 0x45 || echo "")
      c1b=$(rd 0x20 0x1b || echo "")
      c46=$(rd 0x20 0x46 || echo "")
      x57_03=$(rd 0x57 0x03 || echo "")
      p21=$(rd_verb 0x21 0xf07 || echo "")
      e21=$(rd_verb 0x21 0xf0c || echo "")
      p19=$(rd_verb 0x19 0xf07 || echo "")

      if [ "$c45" != "0x0000d489" ] || [ "$c1b" != "0x00000e6b" ] || \
         [ "$x57_03" != "0x00000da3" ] || [ "$p21" != "0x000000c0" ] || \
         [ "$e21" != "0x00000002" ] || [ "$p19" != "0x00000022" ]; then
        need_fix=1
      elif [[ "$c46" =~ ^0x[0-9a-fA-F]+$ ]] && (( (c46 & 0x00f0) == 0 )); then
        need_fix=1
      fi

      if [ "$need_fix" -eq 1 ]; then
        apply_hp || true
      fi
    fi
  fi
  sleep 2
done
