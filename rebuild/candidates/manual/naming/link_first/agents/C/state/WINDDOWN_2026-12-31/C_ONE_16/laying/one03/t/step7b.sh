#!/bin/bash
# step7b.sh KIT RUN OUT: gate step 7b alone, with the gate's own lnk.py, onetu and lnk_gained.py. RUN = a gate run folder whose new objects (lv/) and HEAD objects (own_head/) are still there; definers compiled from $W
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; NR=$KITS/${1:?}; R=${2:?}; O=${3:?}; T=${TREE:-$W}; cd $T; LT=$T/tools/decomp_pipeline/linux_lane/lane_tools; KT=$LT/coordinator/kit; mkdir -p $O/odef
# main, 2026-12-27: owners as land_check.sh takes them (OWNERS.tsv); a new row (newrows.py: in NEW_ROWS.tsv and not at HEAD) links on the new side only; every other row of rows.txt must be an owner
owners=$(awk -F'\t' 'NR>1 && $1!=""{print $1}' $NR/OWNERS.tsv | tr '\n' ' '); news=$(python3 $L/v12/one03/t/newrows.py $NR) || exit 1; news=$(echo $news); for a in $news; do echo "7b: new row $a, new side only"; done
x=$(diff <(tr -s ' \t' '\n\n' < $NR/rows.txt | grep . | sort) <(echo $owners $news | tr ' ' '\n' | grep . | sort)); [ -z "$x" ] || { echo "7b: STOP rows.txt is not OWNERS.tsv plus the new rows:" $x; exit 1; }
for a in $(cat $NR/OWNER_DEFINERS.txt); do [ -f $O/odef/$a.obj ] || PYTHONPATH=$L/v12/one03/t python3 -c "
import sys; from lib import *
cc(src('$a'),'$O/odef/$a.obj',flags('$a'))" || exit 1; done
eval "$(sed -n '/^onetu() {/,/^}/p' $KT/land_check.sh)"; L0=$L; L=$R; n=$(onetu $owners $news); L=$L0; h=""; for a in $owners; do h="$h $R/own_head/$a.obj"; done; d=$(ls $O/odef/*.obj 2>/dev/null | tr '\n' ' ')
# main, 27 Dec: never "OK" without a link: stop at 0 objects, at an object that is not there, and (below) without a link log
[ "$(type -t onetu)" = function ] || { echo "7b: STOP onetu was not found in land_check.sh"; exit 1; }
[ "$(echo $n | wc -w)" -gt 0 ] && [ "$(echo $h | wc -w)" -gt 0 ] || { echo "7b: STOP 0 objects to link"; exit 1; }
for x in $n $h $d; do [ -s "$x" ] || { echo "7b: STOP object missing $x"; exit 1; }; done; rm -f $O/on/link.log $O/oh/link.log
python3 -I $LT/c32x/work/lnk.py $O/on $n $d > $O/new.txt 2>&1; python3 -I $LT/c32x/work/lnk.py $O/oh $h $d > $O/head.txt 2>&1; for x in on oh; do [ -f $O/$x/link.log ] || { echo "7b: STOP no link log in $O/$x"; exit 1; }; done; echo $n $d > $O/objs_on; echo $h $d > $O/objs_oh; : > $O/nf
python3 $KT/lnk_gained.py $O/on/link.log $O/oh/link.log $NR/OPTION_S.tsv $O/nf --new-objs=$O/objs_on --head-objs=$O/objs_oh > $O/gained.txt 2> $O/excused.txt
echo "7b: $(echo $n | wc -w) new objects, $(echo $d | wc -w) definers; new: $(head -1 $O/new.txt); HEAD: $(head -1 $O/head.txt); gained $(grep -c . $O/gained.txt)"; cat $O/gained.txt
