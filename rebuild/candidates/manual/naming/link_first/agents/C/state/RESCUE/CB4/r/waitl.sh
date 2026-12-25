# waitl.sh: wait while two full gates run and the one-minute load is above 16 (main); two readings in a row must be free
n=0; until [ $n -ge 2 ]; do g=$(ps -eo args | grep -c "^bash .*/gate_slot.sh .*land_check.sh"); l=$(cut -d. -f1 /proc/loadavg); if [ "$g" -ge 2 ] && [ "$l" -ge 16 ]; then n=0; else n=$((n+1)); fi; sleep 15; done; echo "$(date +%T) free: gates $g load $l"
