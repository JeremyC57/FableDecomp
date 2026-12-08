#!/bin/bash
# pkpost.sh <run> <lvw> <tag>: pk_all on each row object (leaf = SELF_SYMBOLS self) against (a) main HEAD's bindings (FABLE_ROOT=/home/user/FableDecomp,
# read-only) and (b) a symlink shadow of the worktree with the run's SELF_SYMBOLS + TABLE_CHANGES applied (EXTRA_RUNS: earlier runs' tables too).
# -> <run>/logs/pk_<tag>_main.txt, pk_<tag>_post.txt (all lines) and a summary on stdout.
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
R=$1; L=$2; tag=$3; SH=$A/shadow_pk
python3 $A/tools/mkshadow.py $SH $W rebuild/oracles/self_symbols.tsv=$W/rebuild/oracles/self_symbols.tsv rebuild/oracles/reloc_bindings.tsv=$W/rebuild/oracles/reloc_bindings.tsv >/dev/null
for RR in $EXTRA_RUNS $R; do python3 - $SH $RR <<'PY'
import sys,os
SH,R=sys.argv[1:3]; p=SH+'/rebuild/oracles/self_symbols.tsv'
if os.path.exists(R+'/SELF_SYMBOLS.tsv'):
    new={l.split('\t')[0]:l.split('\t') for l in open(R+'/SELF_SYMBOLS.tsv').read().splitlines()[1:]}
    out=[]
    for l in open(p).read().splitlines():
        f=l.split('\t')
        if f[0] in new and new[f[0]]: f=new[f[0]]; new[f[0]]=None
        out.append('\t'.join(f))
    out+=['\t'.join(v) for v in new.values() if v]; open(p,'w').write('\n'.join(out)+'\n')
PY
AT=$(find $W/tools -name apply_table.py | head -1); [ -s $RR/TABLE_CHANGES.tsv ] && FABLE_ROOT=$SH python3 $AT $RR/TABLE_CHANGES.tsv | tail -1; done
while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
: > $R/logs/pk_${tag}_main.txt; : > $R/logs/pk_${tag}_post.txt
tail -n +2 $R/SELF_SYMBOLS.tsv | while IFS=$'\t' read a sym st lg; do
  o=$(find $L -path "*/$a/$a.obj" | head -1); [ -z "$o" ] && { echo "$a NOOBJ"; continue; }
  for side in main post; do
    if [ $side = main ]; then FR=/home/user/FableDecomp; else FR=$SH; fi
    r=$(cd $FR && FABLE_ROOT=$FR env -u TMPDIR -u TMP python3 -I -B $T/pk_all/pk_all.py $o $a --leaf="$sym" --tsv 2>&1)
    echo "== $a" >> $R/logs/pk_${tag}_$side.txt; echo "$r" | cut -f1-12 >> $R/logs/pk_${tag}_$side.txt
    neq=$(echo "$r" | awk -F'\t' '$1 ~ /NEQ/' | wc -l); eq=$(echo "$r" | awk -F'\t' '$1 ~ /^EQ/' | wc -l); na=$(echo "$r" | awk -F'\t' '$1=="NOADDR"' | wc -l)
    echo -e "$a\t$side\tEQ=$eq\tNEQ=$neq\tNOADDR=$na"
  done
done
rm -rf $SH
