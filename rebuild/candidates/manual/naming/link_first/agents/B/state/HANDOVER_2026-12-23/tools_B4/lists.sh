#!/bin/bash
# lists.sh KDIR FAMILY : KIT.tsv + HAND.tsv + own.tsv of a kit, identity targets filled, then kitlists (needs n/ h/ k10/f k10/g homes.txt rows.txt)
cd LANEROOT/p9_b4; source ../p9_b4.env; export S LT FABLE_EXE=/opt/fable_retail/Fable.exe FABLE_ROOT=$PWD/x2; K=$1
python3 tools/mkkit2.py $K $K/rows.txt $K/homes.txt $2 | grep -v ^identity | cut -c1-200
python3 tools/idfix.py $K > /tmp/idf; python3 - $K <<'P'
import sys
K='LANEROOT/p9_b4/'+sys.argv[1]; own={l.split('\t')[0]:l.rstrip('\n').split('\t')[1:] for l in open(K+'/own.tsv')}
L=[l.split('\t') for l in open(K+'/HAND.tsv').read().rstrip('\n').split('\n')]
for q in L:
    if q[3]=='-': assert own[q[0]][0]==own[q[0]][1]; q[1]=q[2]=own[q[0]][0]; q[3]=q[0]; print('self identity',q[0])
open(K+'/HAND.tsv','w').write('\n'.join('\t'.join(q) for q in L)+'\n')
P
mkdir -p $K/ct; cp $K/rows.txt $K/ct/; awk -F'\t' 'BEGIN{OFS="\t"}{print $1,$3,"RELOCATION_MATCH",$3}' $K/own.tsv > $K/ct/SELF_SYMBOLS.tsv; cp k_cn/ct/TABLE_CHANGES.tsv $K/ct/ 2>/dev/null
python3 ../sr/kitlists.py w2 $K/HAND.tsv $K/KIT.tsv 2>&1 | tail -4 | cut -c1-250
