#!/bin/bash
cd "$(dirname "$(readlink -f "$0")")"
for s in try1 gen2 gen3 gen4 gen3 gent;do echo "== $s $(date +%H:%M:%S)"; nice python3 $s.py > log/a_$s.txt 2>&1 || echo "FAILED $s"; tail -3 log/a_$s.txt; done
