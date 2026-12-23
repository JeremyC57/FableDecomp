#!/bin/bash
# wmoves.sh KDIR : in the own clone w2 (clean): the tracker with KDIR/out laid over it (stage, table changes, selves) and KDIR/DESCRIPTIVE.tsv, against _work/trk0; writes KDIR/MOVES.tsv
exec 8>LANEROOT/p9_b4/w2.lock; flock 8; source LANEROOT/p9_b4.env; K=$S/p9_b4/$1; O=$S/p9_b4/_mv3; rm -rf $O; mkdir -p $O; cd $S/p9_b4/w2; export FABLE_ROOT=$PWD W=$PWD
[ -z "$(git status --short rebuild | head -1)" ] || { echo W2_NOT_CLEAN; exit 3; }
git checkout -q --detach $(cat $K/BASE) || exit 3   # trk0 was made at the base of the build; w2 may have moved on
cp -r $K/out/stage/rebuild/. rebuild/
python3 $LT/naming_batch/apply_table.py $K/out/TABLE_CHANGES.tsv > $O/apply.log 2>&1
python3 - $K <<'PY'
import sys,os
KD=sys.argv[1]; ss='rebuild/oracles/self_symbols.tsv'
new={l.split('\t')[0]:l for l in (open(KD+'/out/SELF_SYMBOLS.tsv').read()+(open(KD+'/SELF_ADD.tsv').read() if os.path.exists(KD+'/SELF_ADD.tsv') else '')+(open(KD+'/SELF_FUNCLET.tsv').read() if os.path.exists(KD+'/SELF_FUNCLET.tsv') else '')).splitlines() if l.strip() and not l.startswith('address')}
L=open(ss).read().rstrip('\n').split('\n'); have={l.split('\t')[0] for l in L}
open(ss,'w').write('\n'.join([new.get(l.split('\t')[0],l) for l in L]+[l for a,l in new.items() if a not in have])+'\n')
if os.path.exists(KD+'/DESCRIPTIVE.tsv'): open('rebuild/oracles/descriptive_names.tsv','a').write(''.join('\t'.join(l.split('\t')[1:])+'\n' for l in open(KD+'/DESCRIPTIVE.tsv').read().splitlines()[1:]))
PY
mkdir -p $O/nr; for f in CATALOG_EDITS MANIFEST_RELABEL; do [ -f $K/$f.tsv ] && cp $K/$f.tsv $O/nr/; done   # the gate's steps 1b and 3 (2026-12-23: without them a row read as catalog_standin)
[ -f $O/nr/CATALOG_EDITS.tsv ] && { python3 $LT/coordinator/kit/catalog_edits.py $O/nr >> $O/apply.log 2>&1 || echo "wmoves: catalog_edits failed"; }
[ "$(grep -vc '^address' $O/nr/MANIFEST_RELABEL.tsv 2>/dev/null)" -gt 0 ] 2>/dev/null && { python3 $LT/coordinator/c32/c32book.py relabel $O/nr >/dev/null && python3 $LT/coordinator/relabel_tab.py $O/nr/relabel_in.tsv >> $O/apply.log 2>&1 || echo "wmoves: relabel failed"; }
python3 tools/decomp_pipeline/naming_status.py --out $O/kit > $O/ns.log 2>&1; git checkout -q -- rebuild; git clean -fdq rebuild
python3 - $K $O <<'PY'
import sys
rd=lambda p:{l.split('\t')[0]:l.split('\t')[3] for l in open(p).read().splitlines()[1:]}
h=rd(sys.argv[1]+'/out/_work/trk0/NAMES.tsv'); k=rd(sys.argv[2]+'/kit/NAMES.tsv'); M=[(x,h.get(x,'-'),k.get(x,'-')) for x in sorted(set(h)|set(k)) if h.get(x)!=k.get(x)]
open(sys.argv[1]+'/MOVES.tsv','w').write('address\tfrom\tto\n'+''.join('\t'.join(m)+'\n' for m in M)); print(len(M),'moves'); [print(*m) for m in M]
PY
