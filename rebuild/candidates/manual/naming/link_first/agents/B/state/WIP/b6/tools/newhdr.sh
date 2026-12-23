#!/bin/bash
# newhdr.sh KDIR : the builder takes no new header, so the new header files (only they) become one throwaway commit of the own clone wt2 (push address no_push; never pushed, never merged; BUILD_NOTES 15:12).
# Writes KDIR/BASEREV (the FullDecomp base) and KDIR/NEWHDR.txt; kitfin.py adds the files to the kit as `add` lines.
source /opt/fable_lane/p9_b6/env2; K=$1; cd $W || exit 1
[ "$(git remote get-url --push origin)" = no_push ] && [ -d .git ] || { echo "STOP push address / not an own clone"; exit 1; }
rm -f $K/BASEREV $K/NEWHDR.txt; f=$(git ls-files -o --exclude-standard -- rebuild/include); [ -n "$f" ] || { echo "no new header"; exit 0; }
git rev-parse --short=10 HEAD > $K/BASEREV; echo "$f" > $K/NEWHDR.txt
git add -- $f && git -c user.name=b6 -c user.email=b6@localhost commit -q -m "THROWAWAY (never pushed, never merged): new headers for $(basename $K)" -- $f || exit 1
echo "new headers: $(echo $f), throwaway commit $(git log -1 --format=%h) on $(cat $K/BASEREV)"
