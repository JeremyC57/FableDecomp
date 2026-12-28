#!/bin/bash
# hdrobj.sh KIT FOLDER: before the build: every row that hdrpre.sh found outside the kit (hdrpre/eq_KIT/E0.tsv) compiled with HEAD's headers and with FOLDER/inc before them; objects compared by objnorm.py. OUT = objects that differ.
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; K=${1:?}; D=$L/v12/${2:?}; H=$(ls -d $L/v12/kt/head_*); export O=$S/cb1tmp/hdrobj_$K H D; mkdir -p $O; rm -f $O/*.obj; cd $H
cut -f1 $L/hdrpre/eq_$K/E0.tsv | sort -u | grep -vxFf $D/all.lst > $O/rows.lst; for x in $K; do [ -s $O/add.lst ] && cat $O/add.lst >> $O/rows.lst; done
one() { a=$1; cd $H; fl=$(python3 - $a <<'P'
import re,sys
t=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read().replace('\r',''); i=t.find("Address = '%s'"%sys.argv[1]); b=t[i:t.index('\n    }',i)]; m=re.search(r"CompilerFlags = '([^']*)'",b); print(' '.join(x for x in (m[1] if m else '').split() if x not in('/O2','/Oy','/W3')))
P
); s=$(ls rebuild/src/compiled/*/*/*_$a.cpp); for v in base new; do i=; [ $v = new ] && i="-I$D/inc"; FABLE_ROOT=$H FABLE_REPO=$H nice -n 19 timeout 170 python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $s $O/$a.$v.obj $i -I$H/rebuild/include $fl 2>&1 | grep " error " | head -3 | cut -c1-300; [ -f $O/$a.$v.obj ] || echo "$a $v NO OBJECT"; done; }
export -f one; xargs -a $O/rows.lst -P 2 -I{} bash -c 'one {}'; wc -l < $O/rows.lst; python3 $L/t/objnorm.py $O
