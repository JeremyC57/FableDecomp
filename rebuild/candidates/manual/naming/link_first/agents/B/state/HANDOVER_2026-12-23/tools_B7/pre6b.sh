#!/bin/bash
# pre6b.sh KIT : gate step 6b alone (strongdef_check.py, which runs orphan_check.py --symbols over the new selves) on a clean $W with the kit applied. Resets $W at the end.
source LANEROOT/p9_b7/env2; K=$1; N=$FABLE_KITS_OUT/$K; O=$S/p9_b7/gate2/6b_$K; cd $W || exit 1
[ -z "$(git status --porcelain -- rebuild ghidra_out docs tools)" ] || { echo "worktree not clean"; exit 3; }
KT=$LT/coordinator/kit; [ -n "$REUSE" ] || rm -rf $O; mkdir -p $O/lv $O/own_head; A=$(cat $N/rows.txt)
[ -n "$REUSE" ] || for a in $A; do bash $S/p9_b7/k30x/one.sh $a $O/own_head; done                                   # HEAD objects
cp -r $N/stage/rebuild/. rebuild/
[ -s $N/CATALOG_EDITS.tsv ] && python3 - $N/CATALOG_EDITS.tsv <<'P'
import re,sys
p='rebuild/build_candidates.ps1'; raw=open(p,'rb').read(); t=raw.decode('utf-8-sig')
for l in open(sys.argv[1]).read().splitlines()[1:]:
    a,f,o,n=l.split('\t')[:4]; m=re.search(r"        Address = '%s'\r?(\n)"%a,t); e=t.index('    }',m.end()); b=t[m.end():e]; assert o=='-' and f not in b
    i=b.index('        PassPattern'); t=t[:m.end()]+b[:i]+"        %s = '%s'"%(f,n)+('\r\n' if '\r\n' in b else '\n')+b[i:]+t[e:]
open(p,'wb').write((b'\xef\xbb\xbf' if raw[:3]==b'\xef\xbb\xbf' else b'')+t.encode())
P
FABLE_ROOT=$W python3 $LT/naming_batch/apply_table.py $N/TABLE_CHANGES.tsv > $O/apply.log 2>&1
python3 - $N/SELF_SYMBOLS.tsv <<'P'
import sys
p='rebuild/oracles/self_symbols.tsv'; new={l.split('\t')[0]:l for l in open(sys.argv[1]).read().splitlines() if l.strip()}; L=open(p,encoding='utf-8').read().rstrip('\n').split('\n'); out=[]; seen=set()
for l in L:
    a=l.split('\t')[0]; out.append(new.get(a,l)); seen.add(a)
open(p,'w',encoding='utf-8').write('\n'.join(out+[l for a,l in new.items() if a not in seen])+'\n')
P
for a in $A; do d=$O/lv/${a:0:2}/${a:2:2}/$a; [ -n "$REUSE" ] && [ -s $d/$a.obj ] && continue; mkdir -p $d; bash $S/p9_b7/k30x/one.sh $a $d; done
CENSUS_CACHE=${CENSUS_CACHE:-$S/census/cache} GATE_JOBS=2 flock LANEROOT/strong6b.lock nice -n 10 python3 $KT/strongdef_check.py $N $O $A > $O/run.txt 2>&1; rc=$?
echo "PRE6B $K rc=$rc rows=$(echo $A | wc -w)"; tail -25 $O/run.txt | cut -c1-260
git -C $W reset -q --hard; git -C $W clean -fdq -- rebuild ghidra_out docs tools naming
