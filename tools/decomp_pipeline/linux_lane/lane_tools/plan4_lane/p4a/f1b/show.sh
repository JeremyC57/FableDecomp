#!/bin/bash
# show.sh ADDR PATTERN : copy the row source into f1b/new (if absent) and show matching lines with numbers
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; cd $S/wt_p4a10
a=$1; f=$(ls rebuild/src/compiled/00/${a:2:2}/*_$a.cpp); n=$S/p4a/f1b/new/$(basename $f)
[ -f $n ] || cp $f $n
echo "## $a $(basename $f)"; grep -n -E "$2" $n | cut -c1-260
