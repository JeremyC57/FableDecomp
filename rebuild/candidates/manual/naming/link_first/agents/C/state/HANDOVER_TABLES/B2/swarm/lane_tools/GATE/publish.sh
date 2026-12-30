# publish.sh KIT ACCEPTED_SHA: after GATES_PASS: checks the sha, the last log line and scratch paths, copies the kit to B2/kits, commits and pushes to FullDecomp-B only
S=SCRATCH; N=$1; K=$S/codex_review/kits/$N; cd /home/user/FableDecomp || exit 1; [ "$(git branch --show-current)" = FullDecomp-B ] || { echo "wrong branch"; exit 1; }
(cd $S/swarm/tool; python3 selreadme.py $K | grep STOP) && { echo "STOP selections not named in the README"; exit 1; }; s=$(KITS=$S/codex_review/kits bash $S/lanes/CB1/t/stagesha.sh $N); [ "$s" = "$2" ] || { echo "STOP sha $s"; exit 1; }
[ "$(tail -1 $K/logs/land_check.log)" = "KIT_${N}_GATES_PASS" ] || [ "$(tail -1 $K/logs/land_check.log)" = "KIT_${N}_BUILDER_PASS $(tail -n +2 $K/FILES.tsv | cut -f1,2 | sha1sum | cut -c1-40)" ] || { echo "STOP no pass"; exit 1; }
for o in $S/lanes/C*/keep_$N/OUTSIDE_COPIES.txt; do [ -s $o ] && cp $o $K/logs/; done   # C, 30 Dec 15:06: the list of step 6b goes along when it has a line
sed -i -E 's#/tmp/claud[e]-0/s/[0-9]+/scratchpad#$S#g' $K/logs/*.log; grep -rlE '/tmp/claud[e]|drive\.google|rubi[k]s' $K && { echo "STOP private text"; exit 1; }; grep -c GATEDSHA $K/README.md | sed 's/^/open tokens /'
G=$(cut -c1-10 $K/logs/GATED_AT.txt); grep -q "ated at $G" $K/README.md || { echo "STOP README gate commit"; exit 1; }
rm -f "$K/logs/DIFF_KINDS.txt"; [ -s $S/research/rd_$N/names_here.tsv ] && cp $S/research/rd_$N/names_here.tsv $K/logs/ ; [ -s $S/research/rd_$N/names_open.tsv ] && cp $S/research/rd_$N/names_open.tsv $K/logs/   # C, 30 Dec: not over 400k; the ?A0x lines go along
B=rebuild/candidates/manual/naming/link_first/agents/C/state/HANDOVER_TABLES/B2; rm -rf $B/kits/$N $B/in/$N; cp -r $K $B/kits/; sed -i "s/^| $N | \([^|]*\) |.*/| $N | \1 | $(tail -1 $K/logs/land_check.log | cut -d" " -f1) at $G, sha ${s:0:10}, in \`kits\/$N\`; C stores it, A lands it |/" $B/STATE.md
git add -A -- $B; git commit -q -m "docs: $N passed its check on the second builder machine

Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>
Claude-Session: https://claude.ai/code/SESSION"
timeout 60 git push -u origin FullDecomp-B 2>&1 | tail -1; echo "pushed $(git rev-parse --short=10 HEAD), files $(git ls-files $B/kits/$N | wc -l) of $(find $K -type f | wc -l)"
