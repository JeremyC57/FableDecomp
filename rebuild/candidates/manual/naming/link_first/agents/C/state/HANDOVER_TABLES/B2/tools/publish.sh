# publish.sh KIT ACCEPTED_SHA: after GATES_PASS: checks the sha, the last log line and scratch paths, copies the kit to B2/kits, commits and pushes to FullDecomp-B only
S=/tmp/claude-0/s/912842151751/scratchpad; N=$1; K=$S/codex_review/kits/$N; cd /home/user/FableDecomp || exit 1; [ "$(git branch --show-current)" = FullDecomp-B ] || { echo "wrong branch"; exit 1; }
s=$(KITS=$S/codex_review/kits bash $S/lanes/CB1/t/stagesha.sh $N); [ "$s" = "$2" ] || { echo "STOP sha $s"; exit 1; }
[ "$(tail -1 $K/logs/land_check.log)" = "KIT_${N}_GATES_PASS" ] || { echo "STOP no pass"; exit 1; }
sed -i -E 's#/tmp/claude-0/s/[0-9]+/scratchpad#$S#g' $K/logs/*.log; grep -rlE '/tmp/claude|drive\.google|rubiks' $K && { echo "STOP private text"; exit 1; }; grep -c GATEDSHA $K/README.md | sed 's/^/open tokens /'
G=$(cut -c1-10 $K/logs/GATED_AT.txt); grep -q "ated at $G" $K/README.md || { echo "STOP README gate commit"; exit 1; }
B=rebuild/candidates/manual/naming/link_first/agents/C/state/HANDOVER_TABLES/B2; rm -rf $B/kits/$N $B/in/$N; cp -r $K $B/kits/; sed -i "s/^| $N | \([^|]*\) |.*/| $N | \1 | KIT_${N}_GATES_PASS at $G, sha ${s:0:10}, in \`kits\/$N\`; C stores it, A lands it |/" $B/STATE.md
git add -A -- $B; git commit -q -m "docs: $N passed its full gate on the second builder machine

Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>
Claude-Session: https://claude.ai/code/session_011aNt1XhjrfYtU4qDrkUzhG"
timeout 60 git push -u origin FullDecomp-B 2>&1 | tail -1; echo "pushed $(git rev-parse --short=10 HEAD), files $(git ls-files $B/kits/$N | wc -l) of $(find $K -type f | wc -l)"
