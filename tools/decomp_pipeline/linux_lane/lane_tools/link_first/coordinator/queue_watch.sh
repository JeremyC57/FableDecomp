#!/bin/bash
# queue_watch.sh [once]: one line per landing-queue event (landed, refused, stopped, drained), plus runner death, a kit with no file activity for 25 min,
# a kit over 60 min, and low disk. The place in landq.log is kept in $S/queue_watch.pos, so a restart misses nothing. Read-only apart from its own state files.
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; cd $S || exit 1; P=queue_watch.pos; W=queue_watch.warned; touch $W
[ -s $P ] || wc -l < landq.log > $P
left(){ awk -F'\t' 'FILENAME!=ARGV[ARGC-1]{d[$1]=1; next} !($1 in d){print $1}' landq.done landq.aside landq.txt | tr '\n' ' '; }
warn(){ grep -qxF "$1" $W || { echo "$1" >> $W; echo "$2"; }; }   # each warning once
while true; do
  n=$(cat $P); t=$(wc -l < landq.log)
  if [ "$t" -gt "$n" ]; then
    sed -n "$((n+1)),${t}p" landq.log | grep -E 'landed|SET ASIDE|FAILED|drained|dirty|sync with|no kit folder|error' | while IFS= read -r l; do echo "QUEUE $l | left: $(left)"; done
    echo "$t" > $P
  fi
  cur=$(grep -E ' start \(' landq.log | tail -1); k=$(echo "$cur" | awk '{print $2}'); tag=$(echo "$cur" | sed -E 's/.*\((.*)\)/\1/')
  if ! pgrep -f "^bash $S/landq4.sh" > /dev/null; then warn "dead $t" "QUEUE RUNNER NOT RUNNING (last: $(tail -1 landq.log); stop file: $(cat landq.stop 2>/dev/null))"
  elif [ -n "$k" ] && ! grep -qE "^[0-9:]+ $k (landed|SET ASIDE|FAILED)" <(tail -3 landq.log); then
    d=land_${tag}_$k; t0=$(stat -c %Y landq.log); now=$(date +%s)
    if [ -d $d ] && [ $((now-t0)) -gt 1500 ]; then
      a=$(find $d land_${tag}_$k.out land_${tag}_$k.log -newermt "@$((now-1500))" -type f 2>/dev/null | head -1)
      [ -z "$a" ] && warn "stall $k $t0" "QUEUE STALLED? $k: no file written for 25 min"
    fi
    [ $((now-t0)) -gt 3600 ] && warn "long $k $t0" "QUEUE SLOW: $k has run for over 60 min"
  fi
  [ -z "$(left)" ] && warn "empty $t" "QUEUE EMPTY: every kit is landed or set aside"
  m=$(df --output=avail -BM / | tail -1 | tr -dc 0-9); [ "$m" -lt 4400 ] && warn "disk $(date +%H)" "DISK LOW: $m MB free"
  [ "$1" = once ] && exit 0
  sleep 20
done
