# w2get.sh ADDR... : HEAD text of the rows into the small second tree $L/w2 (for trials while a kit build uses the worktree)
cd $W; for a in "$@"; do f=$(git ls-tree -r --name-only ${BASE:-HEAD} -- rebuild/src/compiled/${a:0:2}/${a:2:2} rebuild/src/compiled/${a:0:2}/$(echo ${a:2:2}) | grep "_$a.cpp" | head -1); git show ${BASE:-HEAD}:$f > $L/w2/$f; done
