#!/bin/bash
# test_fin_merge.sh: omerge of fin.sh and mergefix.py in throwaway repositories: a free merge, a lock that goes away, a lock that stays, a real conflict
C=$(cd "$(dirname "$0")" && pwd); bad=0
eval "$(sed -n '/^waitlock() /p' "$C/fin.sh" | sed 's/seq 1 60/seq 1 1/; s/sleep 2/sleep 0.1/')"; eval "$(sed -n '/^omerge() /,/^  \[.*done; return 1; }/p' "$C/fin.sh" | sed 's/sleep 2/sleep 0.5/')"
repo() { D=$(mktemp -d); cd "$D" || exit 1; git init -q -b a .; git config user.email t@t; git config user.name t; git config commit.gpgsign false
  echo 1 > f; git add f; git commit -qm 0; git checkout -q -b b; echo "$1" > "$2"; git add "$2"; git commit -qm b; git checkout -q a; echo A > h; echo "$3" > f; git add h f; git commit -qm a; }
is() { [ "$2" = "$3" ] && echo "ok   $1" || { echo "BAD  $1: $2, wanted $3"; bad=1; }; }
state() { python3 "$C/mergefix.py" >/dev/null && m=0 || m=1; echo "$1 mergefix $m g $(git cat-file -e HEAD:g 2>/dev/null && echo in || echo out)"; }
repo B g 1;                                                         omerge b >/dev/null 2>&1; is "free merge" "$(state $?)" "0 mergefix 0 g in"
repo B g 1; touch .git/index.lock; git merge -q --no-edit b >/dev/null 2>&1; rm .git/index.lock; is "the fault: a merge under a lock leaves MERGE_HEAD and nothing else, mergefix sees it" "$(state 1) $(git status --porcelain | wc -l)" "1 mergefix 1 g out 0"
repo B g 1; touch .git/index.lock; (sleep 1.2; rm .git/index.lock) & omerge b >/dev/null 2>&1; is "lock goes away: tried again" "$(state $?)" "0 mergefix 0 g in"; wait
repo B g 1; touch .git/index.lock; omerge b >/dev/null 2>&1; r=$?; rm -f .git/index.lock; is "lock stays: no merge, reported" "$(state $r)" "1 mergefix 1 g out"
repo 2 f 3; omerge b >/dev/null 2>&1; is "real conflict: one try, reported" "$(state $?) $(git diff --name-only --diff-filter=U)" "1 mergefix 1 g out f"
[ $bad = 0 ] && echo OK; exit $bad
