#!/bin/bash
# test_merge_c.sh: merge_c.sh on throwaway repositories: a clean hand-off passes, also after merges in both directions; a path outside the allowlist is refused, also from a merge commit.
set -u
SC=$(cd "$(dirname "$0")" && pwd)/${1:-merge_c.sh}; [ -f "${1:-}" ] && SC=$(readlink -f "$1"); W=$(mktemp -d ${S:-/tmp}/mc.XXXXXX); ok=1; L=docs/journal/2026-11/COORDINATION_LOG.md; AC=rebuild/candidates/manual/naming/link_first/agents/C
g() { git -c user.name=t -c user.email=t@t "$@"; }
new() { rm -rf -- "$W/o" "$W/a" "$W/c"; git init -q --bare $W/o; git init -q -b FullDecomp $W/a; cd $W/a; git remote add origin $W/o; git config user.name t; git config user.email t@t; mkdir -p docs/journal/2026-11 $AC tools; echo l > $L; echo x > tools/t; echo r > $AC/README.md
  printf '%s merge=union\n' $L > .gitattributes; g add -A; g commit -qm base; git push -q origin HEAD:FullDecomp HEAD:FullDecomp-C; git clone -q -b FullDecomp-C $W/o $W/c; git -C $W/c config user.name t; git -C $W/c config user.email t@t; }
c() { cd $W/c; eval "$1"; g add -A; g commit -qm c; git push -q origin HEAD:FullDecomp-C; cd $W/a; }
t() { cd $W/a; bash $SC --dry > $W/out 2>&1; local rc=$?; [ $rc = $1 ] && echo "PASS $2" || { echo "FAIL $2 (rc $rc)"; head -5 $W/out; ok=0; }; }
new; c "echo hi >> $L; echo k > $AC/k"; t 0 "clean hand-off"
new; c "echo y > tools/t"; t 3 "a tool changed by C is refused"
new; c "echo y > tools/t"; c "echo x > tools/t"; t 3 "changed and taken back is still named"
# both directions: A changes a tool, C merges A, A merges an older C, both go on
new; c "echo c1 >> $L"; cd $W/a; echo a1 > tools/t; g commit -qam a1; git push -q origin HEAD:FullDecomp; old=$(git -C $W/c rev-parse HEAD); git -C $W/c fetch -q; (cd $W/c; g merge -q --no-edit origin/FullDecomp; echo c2 >> $L; g commit -qam c2; git push -q origin HEAD:FullDecomp-C)
g fetch -q; g merge -q --no-edit $old; echo a2 > tools/u; g add -A; g commit -qm a2; t 0 "merges in both directions, nothing of C outside"
new; cd $W/a; echo a1 > $AC/z; g add -A; g commit -qm a1; git push -q origin HEAD:FullDecomp; cd $W/c; git fetch -q; echo c >> $L; g commit -qam c; g merge -q --no-commit origin/FullDecomp; echo evil > tools/t; g add -A; g commit -qm merge; git push -q origin HEAD:FullDecomp-C; t 3 "a tool changed inside a merge commit is refused"
cd /; rm -rf -- "$W"; [ $ok = 1 ] && echo "ALL PASS"; [ $ok = 1 ]
