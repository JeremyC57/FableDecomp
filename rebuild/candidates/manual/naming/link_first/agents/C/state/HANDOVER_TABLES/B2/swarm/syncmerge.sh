#!/bin/bash
# syncmerge.sh : fetch, merge origin/FullDecomp then origin/FullDecomp-C into FullDecomp-B and push. Account A keeps the B2 folder out of FullDecomp (a merge would delete it here): the folder always stays exactly as ours.
cd /home/user/FableDecomp || exit 1; P=rebuild/candidates/manual/naming/link_first/agents/C/state/HANDOVER_TABLES/B2; [ -z "$(git status --porcelain | head -1)" ] || { echo "STOP not clean"; exit 1; }; [ "$(git branch --show-current)" = FullDecomp-B ] || exit 1
git fetch -q origin FullDecomp FullDecomp-C
for b in FullDecomp FullDecomp-C; do git merge-base --is-ancestor origin/$b HEAD && continue; h=$(git rev-parse HEAD); git merge -q --no-ff --no-commit origin/$b >/dev/null 2>&1; git rm -rq --cached --ignore-unmatch $P; rm -rf /home/user/FableDecomp/rebuild/candidates/manual/naming/link_first/agents/C/state/HANDOVER_TABLES/B2; git checkout $h -- $P
 u=$(git diff --name-only --diff-filter=U); [ -z "$u" ] || { echo "STOP conflict outside: $u"; exit 1; }; git commit -q -m "Merge remote-tracking branch 'origin/$b' into FullDecomp-B"; [ -z "$(git diff --name-only $h HEAD -- $P | head -1)" ] && echo "merged $b, B2 as before" || { echo "STOP B2 changed"; exit 1; }; done
git push -q -u origin FullDecomp-B; git log -1 --format='%h %s'
