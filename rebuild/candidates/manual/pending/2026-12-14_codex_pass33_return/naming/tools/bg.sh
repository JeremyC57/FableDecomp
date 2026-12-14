#!/bin/bash
# bg.sh <gNN> [rows] : rungroup in the background, log to $S/naming/<gNN>.log
(setsid nohup python3 $S/naming/tools/rungroup.py "$@" > $S/naming/$1.log 2>&1 </dev/null &)
