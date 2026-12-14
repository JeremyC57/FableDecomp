#!/bin/bash
# trk.sh <groupdir> : tracker dry run only (shadow with the group's staged sources, TABLE_CHANGES.tsv, SELF_SYMBOLS.tsv, DESCRIPTIVE.tsv)
source $S/wine/env.sh >/dev/null 2>&1; cd /home/user/FableDecomp; R=$PWD; L=tools/decomp_pipeline/linux_lane/lane_tools; T=$S/naming/tools; G=$1; A=$S/naming/c32a
SH=$G/shadow_t; cp $R/rebuild/oracles/reloc_bindings.tsv $G/tab.tmp; { cat $R/rebuild/oracles/self_symbols.tsv; cat $G/SELF_SYMBOLS.tsv; } > $G/ss.tmp
(cd $G/stage && find rebuild/src -type f | while read f; do echo "$f=$G/stage/$f"; done) > $G/ovl.lst
python3 - $SH $R $G <<'PY'
import sys,subprocess
sh,r,g=sys.argv[1:]; ov=open(g+'/ovl.lst').read().split('\n'); ov=[x for x in ov if x]+[f'rebuild/oracles/reloc_bindings.tsv={g}/tab.tmp',f'rebuild/oracles/self_symbols.tsv={g}/ss.tmp']
sys.argv=['mkshadow.py',sh,r]+ov
exec(open(r+'/tools/decomp_pipeline/linux_lane/lane_tools/c32x/tools/mkshadow.py').read())
PY
FABLE_ROOT=$SH python3 $L/naming_batch/apply_table.py $G/TABLE_CHANGES.tsv > $G/apply_table_shadow.log 2>&1
[ -s $G/RELABEL.tsv ] && python3 $T/relabel_shadow.py $SH $G/RELABEL.tsv
if [ -s $G/DESCRIPTIVE.tsv ]; then rm $SH/rebuild/oracles/descriptive_names.tsv; python3 $T/desc_apply.py $R/rebuild/oracles/descriptive_names.tsv $G/DESCRIPTIVE.tsv > $SH/rebuild/oracles/descriptive_names.tsv; fi
(cd $SH && FABLE_ROOT=$SH python3 tools/decomp_pipeline/naming_status.py --out $G/trk_out --dump-rec $G/trk_new.json > $G/trksim.log 2>&1) || echo "naming_status rc=$?"
python3 $T/moves.py $A/trk/rec.json $G/trk_new.json $G | tee $G/moves.log | head -3; rm -rf $G/trk_out $SH $G/tab.tmp $G/ss.tmp
