#!/bin/bash
# claim.sh "note" addr... : conflict check, then a pushed claim line for the free rows. Conflicts are printed and not claimed.
S=/opt/fable_lane; cd /home/user/FableDecomp; note=$1; shift; . $S/sr/gitsafe.sh; sync_main; C=rebuild/candidates/manual/COORDINATION_CLAIMS.tsv; ok=()
for a in "$@"; do i=$(grep -ci $a $S/p7_inflight/A_INFLIGHT.txt); l=$(grep -i "$a" $C | cut -f1,2,5,6 | tail -1 | tr '\t' ' ' | cut -c1-120); p=$(awk -F'\t' -v a=$a 'index($7","$8,a){print $1,$2,$4}' $S/sr/ASSIGN.tsv | cut -c1-60); k=$(grep -rlE "$a" rebuild/candidates/manual/naming/link_first/agents/B/kits/{B_STRONG_1,B_GETEVENT_1}/FILES.tsv 2>/dev/null | wc -l)
 echo "$a inflight:$i kits:$k plan:[$p] last:[$l]"; if [ $i = 0 ] && ! echo "$l" | { [ -z "$A_FREED" ] && grep -qE "^\S+ A claimed"; } ; then ok+=($a); else echo "   CONFLICT, not claimed"; fi; done
[ ${#ok[@]} = 0 ] && exit; printf '%s\tB\t%s\tnaming\tclaimed\t%s\n' "$(date -u +%F)" "$(IFS=,; echo "${ok[*]}")" "$note" >> $C; git add $C || die add; git commit -q -m "docs: B claims ${#ok[@]} more rows ($note)

Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>
Claude-Session: https://claude.ai/code/session_01DmCq73urckuRBBgX9jt4K1"; push_b; git log origin/FullDecomp-B --oneline -1; echo "claimed ${#ok[@]}, dirty $(git status --short | wc -l)"
