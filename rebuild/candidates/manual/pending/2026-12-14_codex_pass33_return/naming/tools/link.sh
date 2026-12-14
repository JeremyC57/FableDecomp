#!/bin/bash
# link.sh <groupdir> : real VC7.1 link (c32x/work/lnk.py) of the group's new objects + the landed definers of every renamed target
# outside the group (HEAD objects), and the same link with the group's HEAD objects as baseline. Gate: no LNK2005 / LNK1169 the baseline lacks.
source $S/wine/env.sh >/dev/null 2>&1; cd /home/user/FableDecomp; R=$PWD; L=tools/decomp_pipeline/linux_lane/lane_tools; G=$1
export FABLE_ROOT=$R
grp=$(cut -f1 $G/units.tsv); defs=$(tail -n +2 $G/RENAMES.tsv | cut -f2 | sort -u | grep -v -x -F -f <(echo "$grp") | while read t; do grep -q "Address = '$t'" rebuild/build_candidates.ps1 && echo $t; done)
rm -rf $G/def $G/wdef; mkdir -p $G/def
if [ -n "$defs" ]; then python3 $L/recheck.py $G/def $defs > $G/def/recheck.log 2>&1
  LANDVERIFY_WORK=$G/wdef timeout 7200 python3 $L/vland.py $G/def/payload.json $G/def/oracle.tsv --recheck-landed > $G/def/grade.log 2>&1 </dev/null; fi
dobj=$(find $G/wdef -name '*.obj' ! -name '*.t.obj' 2>/dev/null | sort)
nobj=$(for a in $grp; do f=$G/wnew/${a:0:2}/${a:2:2}/$a/$a.obj; [ -f $f ] && echo $f; done); hobj=$(for a in $grp; do f=$G/whead/${a:0:2}/${a:2:2}/$a/$a.obj; [ -f $f ] && echo $f; done)
python3 -I $L/c32x/work/lnk.py $G/lnk_new $nobj $dobj > $G/LINK_new.txt 2>&1; python3 -I $L/c32x/work/lnk.py $G/lnk_head $hobj $dobj > $G/LINK_head.txt 2>&1
dups() { grep -a "LNK2005" $1 | sed -E 's/^.*[\\/ ]?([0-9a-f]{8})\.obj : error LNK2005: .*\((\?[^ ]*)\) already defined in ([0-9a-f]{8})\.obj.*$/\2\t\1\t\3/' | sort -u; }
dups $G/lnk_new/link.log > $G/lnk_new.dups; dups $G/lnk_head/link.log > $G/lnk_head.dups
cut -f1 $G/lnk_head.dups | sort -u > $G/lnk_head.syms; grep -v -F -f $G/lnk_head.syms $G/lnk_new.dups > $G/LINK_NEW_DUPS.tsv
echo "definers=$(echo $dobj | wc -w) group_objs=$(echo $nobj | wc -w) new: $(head -1 $G/LINK_new.txt) | head: $(head -1 $G/LINK_head.txt) | new-only dups: $(wc -l < $G/LINK_NEW_DUPS.tsv)" | tee $G/LINK.txt
head -20 $G/LINK_NEW_DUPS.tsv
rm -f $G/lnk_new/lnk.* $G/lnk_head/lnk.*
