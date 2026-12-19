#!/bin/bash
# memwatch.sh <out>: sample VmRSS/VmSize of link.exe processes every 10 s
while true; do for p in $(pgrep -f 'fdlnk710.exe'); do echo "$(date +%T) $p $(grep -E 'VmRSS|VmSize' /proc/$p/status 2>/dev/null | tr -s ' ' | tr '\n' ' ')"; done >> $1; sleep 10; done
