#!/bin/sh
# tree.sh: puts H000 and every G patch into a copy of the sources they touch (all shared headers) and compiles each row from there
cd "$(dirname "$0")/.." && ME=$PWD && W=$ME/../../wt_gen && T=$ME/work/tree && rm -rf $T && mkdir -p $T/rebuild && cp -r $W/rebuild/include $T/rebuild/include
grep -h '^--- a/' groups/G*/rows.patch | cut -c7- | while read f; do mkdir -p "$T/$(dirname "$f")"; cp "$W/$f" "$T/$f"; done
GIT_CEILING_DIRECTORIES=$ME/work python3 tools/apply.py $T H000 $(ls groups | grep ^G) | tail -1
rm -f work/prove_tree.jsonl; . $ME/../../wine/env.sh; cd $ME; nice -n 10 python3 tools/prove.py --tree $T
