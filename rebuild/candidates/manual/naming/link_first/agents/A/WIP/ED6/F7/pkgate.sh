#!/bin/bash
# pkgate.sh KIT : gate step 5 (pk_all, the pick-any copies) as land_check.sh judges it: that step's own text, run on the objects handover.sh left in $L/ho_KIT, in a view of
# the worktree whose reloc_bindings.tsv, self_symbols.tsv and nohome_copies.tsv are as the kit leaves them (its steps 3 and 3n). Changes no tree file. Last line: PKGATE KIT PASS / STOP.
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED2.env;  k=$1; NR=$KITS/$k; HO=$L/ho_$k; cd $W
[ -d $HO/lv ] || { echo "PKGATE $k STOP: no objects in $HO"; exit 1; }
X=$(mktemp -d $L/pkw.XXXX); V=$X/tree; mkdir -p $V/rebuild/oracles $X/l; ln -s $HO/lv $X/l/lv; ln -s $HO/own_head $X/l/own_head
for p in $(ls -A | grep -vxE 'rebuild|\.git'); do ln -s "$W/$p" "$V/$p"; done; for p in $(ls rebuild | grep -vx oracles); do ln -s "$W/rebuild/$p" "$V/rebuild/$p"; done
for p in $(ls rebuild/oracles | grep -vxE 'reloc_bindings.tsv|self_symbols.tsv|nohome_copies.tsv'); do ln -s "$W/rebuild/oracles/$p" "$V/rebuild/oracles/$p"; done
python3 - $NR $V/rebuild/oracles <<'P'
import sys,os
K,O=sys.argv[1:]; R='rebuild/oracles/'; ls=lambda p:open(p,encoding='utf-8',errors='surrogateescape').read().splitlines() if os.path.exists(p) else []
g=lambda p:[l.split('\t') for l in ls(p) if l.strip()]; w=lambda n,L:open(O+'/'+n,'w',encoding='utf-8',errors='surrogateescape').write('\n'.join(L)+'\n')
c=g(K+'/TABLE_CHANGES.tsv')[1:]; d={(q[1].split(' -> ')[0],q[2]) for q in c if q[0] in('delete','replace')}; n=[q for q in g(R+'reloc_bindings.tsv') if tuple(q[:2]) not in d]; h={tuple(q[:2]) for q in n}
for q in c:
    if q[0] in('add','replace') and (q[1].split(' -> ')[-1],q[2]) not in h: n.append([q[1].split(' -> ')[-1]]+q[2:5]); h.add((n[-1][0],n[-1][1]))
w('reloc_bindings.tsv',['\t'.join(q) for q in n])
own={q[0] for q in g(K+'/OWNERS.tsv')[1:]}; new=[l for l in ls(K+'/SELF_SYMBOLS.tsv') if l.strip()]; t=ls(R+'self_symbols.tsv'); have={l.split('\t')[0] for l in t}; rep={l.split('\t')[0]:l for l in new if l.split('\t')[0] in own}
w('self_symbols.tsv',[rep.get(l.split('\t')[0],l) for l in t]+[l for l in new if l.split('\t')[0] not in have])
b=ls(K+'/NOHOME_BOOK.tsv'); b=b[1:] if b and b[0].startswith(('symbol','action')) else b
w('nohome_copies.tsv',ls(R+'nohome_copies.tsv')+b)
P
cp "$W/.git" "$V/.git"   # the view reads HEAD:rebuild/oracles/slot_copy.tsv with git show, as the gate does in the tree
F=tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/land_check.sh; sed -n '/^plan() {/,/^}$/p' $F > $X/plan.sh; sed -n '/^# 5\. pk_all/,/^step 6/p' $F | sed '$d' > $X/step5.sh; [ $(wc -l < $X/step5.sh) -gt 60 ] || { echo "PKGATE $k STOP: step 5 not found in land_check.sh"; exit 1; }
L0=$L; cd $V; export FABLE_ROOT=$V; export L=$X/l; owners=$(tail -n +2 $NR/OWNERS.tsv | cut -f1 | sort -u | tr '\n' ' '); rows=$(grep . $NR/ROWS.txt 2>/dev/null | tr '\n' ' ')
( LT=tools/decomp_pipeline/linux_lane/lane_tools; LC=$LT/coordinator; KT=$LC/kit; GATE_JOBS=2; ostop=""; step() { :; }; stop() { echo "STOP $*"; exit 1; }; . $X/plan.sh
  # step 0d of the gate: the landed emitters of PK_DEBT.tsv, compiled from HEAD's text (the tree is clean here), for step 5's own comdat_cmp comparison
  if [ -s $NR/PK_DEBT.tsv ]; then mkdir -p $L/debt; awk -F'\t' 'NR>1 && $3!=""{print $3}' $NR/PK_DEBT.tsv | sort -u > $L/debt/emitters.txt; plan $L/debt/emitters.txt > $L/debt/plan.tsv
    while IFS=$'\t' read a src fl; do python3 -I $LT/c32x/fx/cc.py rebuild/src/compiled/$src $L/debt/$a.obj $fl > $L/debt/$a.log 2>&1 || stop "debt emitter $a does not compile"; done < $L/debt/plan.tsv; fi
  . $X/step5.sh ) > $X/out.txt 2>&1; rc=$?
[ "$2" = v ] && cat $X/out.txt || grep -E "STOP|pk_all EQ|copies gained:|Error|rror:" $X/out.txt | cut -c1-300; cp $X/out.txt $L0/pkgate_$k.txt; [ $rc = 0 ] && grep -q "^pk_all EQ" $X/out.txt && echo "PKGATE $k PASS" || echo "PKGATE $k STOP"
