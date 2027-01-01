#!/bin/bash
# ownlink.sh KIT : gate step 7b (owner link) for a built kit, on the builder's objects in <kit>/_work/obj, else ho_KIT (new and HEAD), with the gate's own lnk.py and lnk_gained.py. rc 1 when a symbol or a definer is gained.
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED7.env; cd $W; T=tools/decomp_pipeline/linux_lane/lane_tools; k=$1; K=$KITS/$k; D=$L/ol_$k; rm -rf "$D"; mkdir -p $D/n $D/h
rows=$(awk -F'\t' 'NR>1&&$1!=""{print $1}' $K/OWNERS.tsv | tr '\n' ' ')
[ -s $K/OPTION_S.tsv ] && [ $(wc -l < $K/OPTION_S.tsv) -gt 1 ] && echo "NOTE: OPTION_S rows, each links as its own object here"
[ -s $K/OWNER_DEFINERS.txt ] && echo "NOTE: OWNER_DEFINERS.txt is not empty, its rows are not in this link"
THIN=" $(awk -F"\t" "NR>1{print \$1}" $K/OPTION_S.tsv | tr "\n" " ") "
n=0; H=$L/ho_$k; for a in $rows; do { cp $K/_work/obj/$a.new.obj $D/n/$a.obj || cp $H/lv/${a:0:2}/${a:2:2}/$a/$a.obj $D/n/$a.obj; } 2>/dev/null && { cp $K/_work/obj/$a.head.obj $D/h/$a.obj || cp $H/own_head/$a.obj $D/h/$a.obj; } 2>/dev/null && n=$((n+1)); done; [ $n = $(wc -w <<<"$rows") ] || { echo "objects missing: $n of $(wc -w <<<"$rows")"; exit 2; }
export FABLE_ROOT=$W
for t in $THIN; do rm -f $D/n/$t.obj; done; echo "left out of the new link (Option S, their unit is linked): $THIN"
for s in n h; do ls $D/$s/*.obj | tr '\n' ' ' > $D/objs_$s.txt; timeout 320 nice -n 10 python3 -I $T/c32x/work/lnk.py $D/lnk_$s $D/$s/*.obj > $D/LINK_$s.txt 2>&1; [ -f $D/lnk_$s/link.log ] || { echo "no link.log ($s)"; tail -3 $D/LINK_$s.txt; exit 2; }; done
: > $D/NEXTFIX.txt; python3 $T/coordinator/kit/lnk_gained.py $D/lnk_n/link.log $D/lnk_h/link.log $K/OPTION_S.tsv $D/NEXTFIX.txt --new-objs=$D/objs_n.txt --head-objs=$D/objs_h.txt > $D/gained.txt 2> $D/excused.txt
echo "OWNLINK $k: $n owner objects: new $(head -1 $D/LINK_n.txt); HEAD $(head -1 $D/LINK_h.txt); gained $(grep -c . $D/gained.txt)"; cut -c1-260 $D/gained.txt; rm -rf "${D:?}/n" "${D:?}/h"; [ ! -s $D/gained.txt ]
