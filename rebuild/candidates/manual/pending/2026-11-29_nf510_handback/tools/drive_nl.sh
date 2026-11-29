#!/usr/bin/env bash
# drive_nl.sh <tag> <list> <rec.json>: nonleaf501 `one` per row, each under its own `timeout 900`, serial. Launch with nohup.
: ${S:?}; W=$S/w22/agentNF510; source $S/wine/env.sh >/dev/null 2>&1; export LANDVERIFY_WORK=$W/work/lv PYTHONDONTWRITEBYTECODE=1
for a in $(cat $2); do timeout 900 python3 $W/tools/nonleaf501.py one $1 $a $3 >> $W/work/$1/drive_nl.log 2>&1 || echo "RC $? $a" >> $W/work/$1/drive_nl.log; done
echo DRIVE_DONE >> $W/work/$1/drive_nl.log
