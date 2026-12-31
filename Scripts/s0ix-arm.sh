#!/bin/bash
set -euo pipefail

LOG="/var/log/s0ix-arm.log"
ts() { date "+%Y-%m-%d %H:%M:%S"; }

for _ in $(seq 1 30); do
    if /usr/sbin/sysctl -n debug.s0ix.enable >/dev/null 2>&1; then
        break
    fi
    sleep 1
done

if ! /usr/sbin/sysctl -n debug.s0ix.enable >/dev/null 2>&1; then
    echo "[$(ts)] ERROR: debug.s0ix sysctl not present after 30s" >> "$LOG"
    exit 1
fi

/usr/sbin/sysctl -w \
    debug.s0ix.wait=2 \
    debug.s0ix.amd_cstate=2 \
    debug.s0ix.period=250 \
    debug.s0ix.safety=0 \
    debug.s0ix.ec_wake=15,32 \
    debug.s0ix.dark_quiet=1 \
    debug.s0ix.d3=35:00.0,03:00.0 \
    debug.s0ix.l12=00:01.2,00:02.4,00:02.2 \
    debug.s0ix.amd_pmc=1 \
    debug.s0ix.enable=1 >> "$LOG" 2>&1

STAT=$(/usr/sbin/sysctl -n debug.s0ix.stat 2>/dev/null | awk '{for(i=1;i<=NF;i++) if($i~/^(enable|platform|lps0|amd_cs|l12|amd_pmc)=/) printf "%s ", $i}')
echo "[$(ts)] Armed S0ixSleep OK: wait=$(/usr/sbin/sysctl -n debug.s0ix.wait) amd_cstate=$(/usr/sbin/sysctl -n debug.s0ix.amd_cstate) period=$(/usr/sbin/sysctl -n debug.s0ix.period) safety=$(/usr/sbin/sysctl -n debug.s0ix.safety) ec_wake=$(/usr/sbin/sysctl -n debug.s0ix.ec_wake) dark_quiet=$(/usr/sbin/sysctl -n debug.s0ix.dark_quiet) d3=$(/usr/sbin/sysctl -n debug.s0ix.d3) l12=$(/usr/sbin/sysctl -n debug.s0ix.l12) amd_pmc=$(/usr/sbin/sysctl -n debug.s0ix.amd_pmc) enable=$(/usr/sbin/sysctl -n debug.s0ix.enable) | $STAT" >> "$LOG"
