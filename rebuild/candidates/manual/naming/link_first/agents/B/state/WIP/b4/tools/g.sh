#!/bin/bash
# g.sh ADDR KIND T [gen1 args] [-- extra flags] : generate $PWD/ADDR.cpp, grade, show errors / NEQ copies
source /opt/fable_lane/p9_b4.env; X=$S/p9_b4/tools; a=$1; shift; g=(); while [ $# -gt 0 ] && [ "$1" != -- ]; do g+=("$1"); shift; done; shift
python3 $X/gen1.py $PWD/$a.cpp "${g[@]}" || exit 1
bash $X/t.sh $a.cpp $a "$@"
