#!/bin/bash
# restart_recover.sh: after a container restart, undo a half-applied landing in the main tree and start the landing queue again. Refuses when the runner
# is alive, or when a changed file is neither a file of the interrupted kit nor a table the landing edits. Saves the diff first.
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; cd /home/user/FableDecomp || exit 1; T=$(date +%m%d_%H%M)
pgrep -f "^bash $S/landq4.sh" >/dev/null && { echo "runner is alive: nothing to do"; exit 0; }
cur=$(grep -E ' start \(' $S/landq.log | tail -1); k=$(echo "$cur" | awk '{print $2}'); tag=$(echo "$cur" | sed -E 's/.*\((.*)\)/\1/'); kd=$(awk -F'\t' -v k="$k" '$1==k{print $4}' $S/landq.txt | tail -1)
echo "boot $(uptime -s); last kit $k ($tag) in $kd; HEAD $(git log -1 --format='%h %s' | cut -c1-90)"
n=$(git status --porcelain | wc -l)
if [ $n -gt 0 ]; then
  git diff > $S/restart_$T.$k.patch; git status --porcelain > $S/restart_$T.$k.status
  python3 - "$kd/$k/FILES.tsv" <<'PY' || { echo "REFUSED: files outside the kit, look by hand"; exit 1; }
import sys,subprocess,re
fs={l.split('\t')[0] for l in open(sys.argv[1]).read().splitlines()[1:]}
d=[l[3:] for l in subprocess.run(['git','status','--porcelain','-uall'],capture_output=True,text=True).stdout.splitlines()]
x=[f for f in d if f not in fs and not re.match(r'(rebuild/(oracles|manifest)/|rebuild/(COVERAGE|build_candidates)|README\.md$|ghidra_out/labels_|docs/|rebuild/candidates/manual/)',f)]
print(len(d),'changed files,',len(x),'outside the kit',x[:10]); sys.exit(1 if x else 0)
PY
  [ -n "$(git ls-files --others --exclude-standard | head -1)" ] && { echo "REFUSED: untracked files, look by hand:"; git ls-files --others --exclude-standard | head; exit 1; }
  git reset -q; git diff --name-only > $S/restart_$T.files; git checkout -q --pathspec-from-file=$S/restart_$T.files --
fi
[ -z "$(git status --porcelain)" ] || { echo "tree still dirty"; exit 1; }
[ -d $S/land_${tag}_$k ] && mv $S/land_${tag}_$k $S/land_${tag}_$k.interrupted_$T
echo "$(date +%T) container restart: $k restored, will run again" >> $S/landq.log; nohup setsid bash $S/landq4.sh >> $S/landq.log 2>&1 < /dev/null &
sleep 3; pgrep -f "^bash $S/landq4.sh" >/dev/null && echo "queue runner started"
