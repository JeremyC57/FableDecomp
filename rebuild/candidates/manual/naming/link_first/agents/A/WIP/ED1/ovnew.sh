#!/bin/bash
# ovnew.sh : fill $L/ov from origin/FullDecomp's HEAD of the worktree (sources and headers real, all else links)
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED1.env; O=$L/ov; mkdir -p $O/rebuild
C=$(git -C $W rev-parse HEAD); git -C $W archive $C rebuild/include rebuild/src | tar -x -C $O
# rebuild/tests is real too (own copies): a link there let a scratch edit reach the worktree (2026-12-24)
[ -L $O/rebuild/tests ] && unlink $O/rebuild/tests; git -C $W archive $C rebuild/tests | tar -x -C $O
for p in $(ls -A $W | grep -vxE 'rebuild|\.git'); do ln -sfn "$W/$p" "$O/$p"; done; for p in $(ls $W/rebuild | grep -vxE 'include|src|tests'); do ln -sfn "$W/rebuild/$p" "$O/rebuild/$p"; done
. $KEEP/ov.env; rm -f $GIT_INDEX_FILE; git read-tree $C; git update-index -q --refresh >/dev/null; echo $C > $L/ov.base; git status --short -uno | grep -v "^ D\|^ T" | head; du -sm $O
unlink $O/.gitattributes; cp $W/.gitattributes $O/.gitattributes
