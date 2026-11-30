#!/usr/bin/env bash
# drive.sh <tag> <list>: one `witness501.py one` per row, each under its own `timeout 900`; serial (one heavy job). Launch with nohup.
: ${S:?}; W=$S/w22/agentNF519; source $S/wine/env.sh >/dev/null 2>&1; export LANDVERIFY_WORK=$W/work/lv PYTHONDONTWRITEBYTECODE=1
mkdir -p $W/work/$1 $LANDVERIFY_WORK
for a in $(cat $2); do
  [ -f $W/work/$1/xr/$a.json ] && continue
  timeout 900 python3 $W/tools/witness501.py one $1 $a >> $W/work/$1/drive.log 2>&1 || echo "RC $? $a" >> $W/work/$1/drive.log
done
echo DRIVE_DONE >> $W/work/$1/drive.log
