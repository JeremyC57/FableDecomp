#!/bin/bash
# queue.sh g02 g03 ... : rungroup + readme for each group in turn; progress in $S/naming/queue.log
for g in "$@"; do python3 $S/naming/tools/rungroup.py $g > $S/naming/$g.log 2>&1; python3 $S/naming/tools/readme.py $g >> $S/naming/$g.log 2>&1
  G=$S/naming/$g; rm -rf $G/wcen $G/wdef $G/whead $G/wnew $G/cen $G/def $G/lnk_new $G/lnk_head $G/trk_new.json $G/base_rec.json $G/pk/vt_* 2>/dev/null
  echo "$(date +%T) $g $(tail -3 $S/naming/$g.log | head -1)" >> $S/naming/queue.log; done
