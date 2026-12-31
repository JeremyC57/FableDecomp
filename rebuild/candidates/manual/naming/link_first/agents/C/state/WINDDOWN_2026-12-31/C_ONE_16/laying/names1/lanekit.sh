#!/bin/bash
# lanekit.sh NN MODELROW...: the lane 1 files of C_ONE_NN from names1's input, on the present head, made from those of C_ONE_03: drafts folder v12/oneNN, k/C_ONE_NN, kitwork/C_ONE_NN. Then in the background:
# HEAD objects, drafts (compile, own bytes, class tables), chk, hand lines, pack with pretrial (PP_CACHE of the trials). Ends LKEND in v12/oneNN/lk.out. Run it again after a refresh: it makes the folder anew.
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB1; N=$S/swarm/names1; n=${1:?}; shift; K=C_ONE_$n; O=$L/v12/one03; D=$L/v12/one$n; I=$N/in/$K; KD=$L/k/$K; P=$S/swarm/kitwork/$K; [ "$n" != 03 ] || exit 1
HD=$(git -C $S/wt_coord rev-parse HEAD); mkdir -p $D/{src,test,inc/engine,flags,obj,obj_old,nt,kt,t} $KD/kitfiles $P $L/v12/one${n}h/{src,inc/engine}
f3() { sed "s#one03#one$n#g; s#C_ONE_03#$K#g; s#7b5c5be4d2544d5ad312eb23d192120766693e31#$HD#g" "$1" > "$2"; }
for f in $O/t/*; do case $f in *.sh|*.py) f3 $f $D/t/$(basename $f);; esac; done; cp $L/t/thin.tsv $L/t/vtleft_agreed.tsv $D/t/; grep -q dropexp.py $D/t/mkkit.sh || sed -i "s#echo MKKITEND#python3 $N/dropexp.py \$K write; echo MKKITEND#" $D/t/mkkit.sh
for f in copies.py dd.py link.py own.py tabchk.py desc.py chk.sh comp.sh compold.sh go.sh hand.sh pack.sh pt.sh envr.sh; do f3 $O/$f $D/$f; done; echo "export PP_CACHE=$S/pp_cache_trial" >> $D/envr.sh
for h in $D/kt/head_*; do [ -d $h ] && { rm -f $h/rebuild $h/tools $h/ghidra_out; rmdir $h; }; done; H=$D/kt/head_${HD:0:10}; mkdir -p $H; for x in rebuild tools ghidra_out; do ln -sfn $S/wt_coord/$x $H/$x; done
rm -f $D/obj/*.obj $D/obj_old/*.obj $D/src/*.cpp $D/test/*.cpp   # a second run starts from nothing
cut -c1-8 $I/rows.txt | sort -u > $D/all.lst
for a in $(cat $D/all.lst); do cp $I/src/$a.cpp $D/src/$a.cpp; cp $H/rebuild/src/compiled/${a:0:2}/${a:2:2}/*_$a.cpp $L/v12/one${n}h/src/$a.cpp; done
for f in $I/tests/*; do a=$(basename $f | grep -oE "[0-9a-f]{8}(_test)?\.cpp" | cut -c1-8); cp $f $D/test/$a.cpp; done
rm -rf "${D:?}/inc"; mkdir -p $D/inc/engine   # no header of an earlier run stays
for l in $(cut -f2 $I/HDRPATH.tsv); do p=${l#rebuild/include/}; mkdir -p $D/inc/$(dirname $p); cp $I/hdr/$(basename $l) $D/inc/$p; done
cp $I/README.md $L/k/$K.README.md; f3 $L/k/C_ONE_03/after_finish.sh $KD/after_finish.sh; python3 $N/thinof.py $D/all.lst > $D/thin_outside.txt; { echo row; for a in "$@" $(cut -d' ' -f1 $D/thin_outside.txt); do echo $a; done | awk '!s[$0]++'; } > $D/model.rows; cp $D/model.rows $KD/model.tsv
sed -i 's#^P=\$S/cb1tmp/pur_#cp $F/model.rows $L/k/$K/model.tsv   \# mkkit.sh takes it away; with the rows outside whose file includes a text of the kit (the builder joins them itself)\nP=$S/cb1tmp/pur_#' $D/pack.sh; echo one$n > $KD/folder.txt
tail -n +2 $I/MODEL_TESTS.tsv | awk -F'\t' '{print $1"\tHEAD\t"$3}' > $KD/kitfiles/MODEL_TESTS.tsv; [ -s $I/HOME_CHANGE.tsv ] && cp $I/HOME_CHANGE.tsv $KD/kitfiles/; for f in KIT HAND CATALOG_EDITS; do cp $I/$f.tsv $KD/; done
for f in b3_taken.sh build_check_taken.sh taken_ok.sh startb3.sh; do f3 $S/swarm/kitwork/C_ONE_03/$f $P/$f; done; cp $KD/after_finish.sh $P/after_finish.copy
source $D/envr.sh; cd $W; python3 $D/t/localdefs.py one$n > $D/t/ld1; python3 $D/t/localdefs.py one${n}h > $D/t/ld0; cd $D; python3 -I - $K <<'P'
import sys
r=lambda p:{(l.split()[1],l.split()[4].split('::')[-1]):l.split()[4] for l in open(p) if ' SHARED ' in l}
a,b=r('t/ld1'),r('t/ld0'); print('local classes with a shared header: now',len(a),'HEAD',len(b),'new',sorted(set(a)-set(b))); seen=set(); O=['# '+sys.argv[1]]
for l in open('t/ld1'):
    if ' SHARED ' in l:
        q=l.split(); k=(q[1],q[4])
        if k in seen: continue
        seen.add(k); O.append('%s\t%s\t%s'%(q[1],q[4],'stood at HEAD in this row; the names of the kit change, the class does not' if (q[1],q[4].split('::')[-1]) in b else 'NEW'))
open('LOCAL_KEPT.tsv','w').write('\n'.join(O)+'\n')
P
cp LOCAL_KEPT.tsv $KD/kitfiles/; grep -ln "one03\|C_ONE_03" $D/*.* $D/t/*.{sh,py} $KD/* $P/*.sh 2>/dev/null
cat > $D/lk.sh <<Q
source $D/envr.sh; cd $D; renice -n 19 \$\$ >/dev/null
bash compold.sh \$(cat all.lst) > compold.out 2>&1; bash go.sh \$(cat all.lst) > go.out 2>&1; echo "go: \$(ls obj | wc -l) objects of \$(wc -l < all.lst)"; grep -vE "EQUAL|OK\$" go.out | cut -c1-240 | head -30
bash chk.sh > chk.out 2>&1; echo "chk:"; grep -vE "^EQUAL" chk.out | cut -c1-240 | tail -n 25
bash hand.sh $D/all.lst > handrun.out 2>&1; tail -n 3 handrun.out | cut -c1-200; bash pack.sh > pack.out 2>&1; tail -n 40 pack.out | cut -c1-250; echo "LKEND \$(date +%T)"
Q
(setsid nohup bash $D/lk.sh > $D/lk.out 2>&1 &); echo "started $D/lk.out head ${HD:0:10}"
