#!/bin/bash
# gates.sh <groupdir> <tag> : shadow root with the group applied; tracker sim; apply_table --dry; pk_all new (shadow) + head; gained; link
source $S/wine/env.sh >/dev/null 2>&1; cd /home/user/FableDecomp; R=$PWD; L=tools/decomp_pipeline/linux_lane/lane_tools; T=$S/naming/tools; G=$1; TAG=$2
export W=$R A=$S/naming/c32a; PK=$L/pk_all/pk_all.py
(cd $G/stage && find rebuild/src/compiled -name '*.cpp' | while read f; do echo "$f=$G/stage/$f"; done) > $G/respell.lst
# 2 apply_table --dry
FABLE_ROOT=$R python3 $L/naming_batch/apply_table.py $G/TABLE_CHANGES.tsv --dry > $G/apply_table_dry.log 2>&1
# 3 shadow for pk: staged files + changed tables
SH=$G/shadow; cp $R/rebuild/oracles/reloc_bindings.tsv $G/tab.tmp; { cat $R/rebuild/oracles/self_symbols.tsv; cat $G/SELF_SYMBOLS.tsv; } > $G/ss.tmp
python3 $L/c32x/tools/mkshadow.py $SH $R $(cd $G/stage && find rebuild -type f | while read f; do echo "$f=$G/stage/$f"; done) rebuild/oracles/reloc_bindings.tsv=$G/tab.tmp rebuild/oracles/self_symbols.tsv=$G/ss.tmp > /dev/null
FABLE_ROOT=$SH python3 $L/naming_batch/apply_table.py $G/TABLE_CHANGES.tsv > $G/apply_table_shadow.log 2>&1
# 1 tracker (in the same shadow, + descriptive changes)
if [ -s $G/DESCRIPTIVE.tsv ]; then rm $SH/rebuild/oracles/descriptive_names.tsv; python3 $T/desc_apply.py $R/rebuild/oracles/descriptive_names.tsv $G/DESCRIPTIVE.tsv > $SH/rebuild/oracles/descriptive_names.tsv; fi
(cd $SH && FABLE_ROOT=$SH python3 tools/decomp_pipeline/naming_status.py --out $G/trk_out --dump-rec $G/trk_new.json > $G/trksim.log 2>&1) || echo "naming_status rc=$?"
python3 $T/moves.py $A/trk/rec.json $G/trk_new.json $G > $G/moves.log 2>&1; rm -rf $G/trk_out
# vftables
: > $G/VT.tsv
for a in $(cut -f1 $G/units.tsv); do no=$G/wnew/${a:0:2}/${a:2:2}/$a/$a.obj; ho=$G/whead/${a:0:2}/${a:2:2}/$a/$a.obj
  if [ -f $no ] && llvm-objdump -t $no 2>/dev/null | grep -q '??_7'; then n=$(cd $SH && W=$SH FABLE_ROOT=$SH python3 -I $R/$L/coordinator/vtgate2.py $no 2>&1 | tail -1); h=$(W=$R python3 -I $L/coordinator/vtgate2.py $ho 2>&1 | tail -1); printf '%s\tnew: %s\thead: %s\n' $a "$n" "$h" >> $G/VT.tsv; fi; done
mkdir -p $G/pk; : > $G/PK.tsv
tail -n +2 $G/ROWS.tsv | while IFS=$'\t' read a oc hg ht ng nt old new rest; do
  no=$G/wnew/${a:0:2}/${a:2:2}/$a/$a.obj; ho=$G/whead/${a:0:2}/${a:2:2}/$a/$a.obj
  [ -f $no ] && (cd $SH && FABLE_ROOT=$SH timeout 900 python3 -I -B $R/$PK $no $a "--leaf=$new" --tsv --merge-anon --fold-eg > $G/pk/new_$a.tsv 2>&1)
  [ -f $ho ] && (cd $R && FABLE_ROOT=$R timeout 900 python3 -I -B $PK $ho $a "--leaf=$old" --tsv --merge-anon --fold-eg > $G/pk/head_$a.tsv 2>&1)
  python3 -I $L/c32x/fx/gained.py $G/pk/new_$a.tsv $G/pk/head_$a.tsv > $G/pk/gained_$a.txt 2>&1
  c() { grep -v '^#' $1 2>/dev/null | cut -f1 | grep -c "^$2"; }
  printf '%s\tEQ=%s\tNEQ=%s\tNOADDR=%s\thead_NEQ=%s\tgained_holds=%s\tleaf=%s\n' $a $(c $G/pk/new_$a.tsv EQ) $(c $G/pk/new_$a.tsv NEQ) $(c $G/pk/new_$a.tsv NOADDR) $(c $G/pk/head_$a.tsv NEQ) "$(grep -o 'gained holds: [0-9]*' $G/pk/gained_$a.txt | grep -o '[0-9]*$')" "$(grep -m1 '^# leaf' $G/pk/new_$a.tsv | cut -c1-120)" >> $G/PK.tsv
done
rm -rf $SH $G/tab.tmp $G/ss.tmp
