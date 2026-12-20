#!/bin/bash
# chk.sh ADDR... : pause-file hits and unlanded pending-kit hits for each address
source "${B_ENV:?set B_ENV to the producer env file}"
for a in "$@"; do a=$(echo $a | tr A-F a-f | sed 's/^0x//'); 
  for f in $FABLE_PAUSE_FILES; do grep -qi "$a" $f 2>/dev/null && echo "PAUSE $a $f"; done
  for k in $(grep -li "$a" $W/rebuild/candidates/manual/pending/2026-12-*/*/{OWNERS.tsv,ROWS.txt,rows.txt} 2>/dev/null | xargs -r -n1 dirname | sort -u); do
    kn=$(basename $k); [ -n "$(git -C $W log --oneline -1 --grep="$kn")" ] && continue; echo "PENDING $a $kn"; done
done; echo chk_done
