#!/bin/bash
FL=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/names3/flink
until [ $(date +%s) -ge $(date -d '19:33' +%s) ] || ! kill -0 25824 2>/dev/null; do sleep 15; done
if kill -0 25824 2>/dev/null; then
  ls -l /proc/25867/fd 2>/dev/null | grep -o "obj/[0-9a-f]*\.obj" | sort | tail -1 > $FL/salvage_pos.txt
  python3 $FL/memscan.py 25824 $FL/mem_lnk_final.txt > $FL/salvage.out 2>&1
  kill 25820 25824 25867 2>/dev/null; sleep 3; kill -9 25867 2>/dev/null
  echo "salvaged $(date)" >> $FL/salvage.out
else echo "link finished $(date)" >> $FL/salvage.out; fi
