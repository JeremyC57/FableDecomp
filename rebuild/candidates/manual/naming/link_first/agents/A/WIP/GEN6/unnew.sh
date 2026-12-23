#!/bin/bash
# unnew.sh PATCH...: bring $W back to HEAD for my scripts: save the uncommitted diff and a copy of every file it removes to $KEEP/unsaved/, then
# remove by name only the untracked files that these patches add (never git clean), only in wt_gen.
[ "$W" = "$S/wt_gen" ] || { echo "unnew: not wt_gen"; exit 1; }
cd $W; B=$KEEP/unsaved; mkdir -p $B; git diff -- rebuild/src rebuild/tests rebuild/include tools > $B/last.diff.new; [ -s $B/last.diff.new ] && mv $B/last.diff.new $B/last.diff || rm -f $B/last.diff.new
for p in "$@"; do [ -f "$p" ] || continue; awk '/^diff --git/{f=$4; sub("^b/","",f)} /^new file mode/{print f}' "$p" | while read f; do
  [ -f "$f" ] || continue; git ls-files --error-unmatch "$f" > /dev/null 2>&1 && continue; cp --parents "$f" $B/ && rm -f "$f"; done; done
if [ -n "$KEEPTOOLS" ]; then git checkout -q -- rebuild; else git checkout -q -- rebuild tools; fi
