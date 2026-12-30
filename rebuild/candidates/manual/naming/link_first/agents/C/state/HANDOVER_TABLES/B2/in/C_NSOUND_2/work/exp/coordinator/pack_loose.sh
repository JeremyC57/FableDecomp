#!/bin/bash
# pack loose git objects in chunks of similar size; every pack is verified before the loose copies (now duplicates) go. Nothing is dropped: unreachable objects are packed too.
# Usage: pack_loose.sh REPO WORKDIR [CHUNKS]   (REPO: the main checkout, not a worktree; WORKDIR: empty folder for the lists; run again to go on)
D=$(mkdir -p "$2" && cd "$2" && pwd) || exit 1; cd "$1" || exit 1; N=${3:-60}
if [ ! -s $D/list.txt ]; then
  find .git/objects -mindepth 2 -maxdepth 2 -type f -path '.git/objects/[0-9a-f][0-9a-f]/*' -mmin +60 ! -name 'tmp_*' | awk -F/ '{print $3 $4}' > $D/ids.txt
  git cat-file --batch-check='%(objecttype) %(objectsize) %(objectname)' < $D/ids.txt | sort -k1,1 -k2,2nr > $D/list.txt
fi
wc -l < $D/list.txt; done=$(cat $D/pos 2>/dev/null || echo 0); tot=$(wc -l < $D/list.txt)
for i in $(seq $N); do
  [ $done -ge $tot ] && { echo ALL_DONE; break; }
  free=$(df -m --output=avail / | tail -1); [ $free -lt 4200 ] && { echo "STOP free $free"; break; }
  # a chunk: at most 1.5 GB unpacked or 20000 objects
  tail -n +$((done+1)) $D/list.txt | awk '{s+=$2; n++; if(n>1 && (s>1.5e9 || n>20000)) exit; print $3}' > $D/chunk.txt; n=$(wc -l < $D/chunk.txt)
  t=$(date +%s); h=$(nice -n 15 git pack-objects --window=8 --depth=30 --window-memory=400m --threads=1 -q .git/objects/pack/pack < $D/chunk.txt) || { echo "FAILED pack"; break; }
  nice -n 15 git verify-pack .git/objects/pack/pack-$h.idx || { echo "FAILED verify $h"; break; }
  [ $(git show-index < .git/objects/pack/pack-$h.idx | wc -l) = $n ] || { echo "FAILED count $h"; break; }
  nice -n 15 git prune-packed -q; done=$((done+n)); echo $done > $D/pos
  echo "$(date +%T) $done/$tot +$n in $(( $(date +%s)-t )) s, pack $(( $(stat -c %s .git/objects/pack/pack-$h.pack)/1048576 )) MB, free $(df -m --output=avail / | tail -1) MB"
done
echo END
