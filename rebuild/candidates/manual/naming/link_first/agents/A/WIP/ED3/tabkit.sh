#!/bin/bash
[ $# = 3 ] && [[ "$1" == E3_* ]] || { echo "usage: tabkit.sh E3_KIT ROWSFILE TEXTDIR"; exit 1; }
# tabkit.sh KIT ROWSFILE TEXTDIR : (ED3) prep and build of a kit that only changes class tables: TEXTDIR/<addr>.cpp are the finished row texts (snapshot already checked against HEAD), no name changes, --model for all rows
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED3.env; export WINEPREFIX=$S/wine/prefix2; cd $W || exit 1; T=tools/decomp_pipeline/linux_lane/lane_tools; k=$1; D=$KEEP/$k; mkdir -p $D
exec 9>$L/tabkit.lock; flock -n 9 || { echo "## another tabkit.sh runs"; exit 1; }
[ -z "$(git status --porcelain -- rebuild)" ] || { echo "## not clean"; exit 1; }; [ $(df -m /tmp | tail -1 | awk '{print $4}') -gt 5000 ] || { echo "## disk"; exit 1; }
[ "$2" -ef $D/rows.txt ] || cp $2 $D/rows.txt; [ ! -d "$KITS/$k" ] || mv "$KITS/$k" "$L/old_${k}_$(date +%s)"
python3 - $D <<'P' || exit 1
import sys,re,os
D=sys.argv[1]; own={}
for l in open('rebuild/oracles/self_symbols.tsv',encoding='utf-8',errors='replace'):
    q=l.rstrip('\n').split('\t'); own.setdefault(q[0],q[1])
rows=open(D+'/rows.txt').read().split(); f=open(D+'/KIT.tsv','w'); f.write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n')
for a in rows:
    if a not in own:
        import glob; m=re.search(r'^// Leaf:\s*(\S+)',open(glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0],errors='replace').read(),re.M); own[a]=m.group(1) if m else ''
        if not m: print('no self',a)
    f.write('\t'.join([a,'RS2','table','row','class_table',own.get(a,''),a,''])+'\n')
open(D+'/MODEL.tsv','w').write('row\twhy\n'+''.join(a+'\tclass table\n' for a in rows))
P
echo "base $(git log --oneline -1 | cut -c1-90)"; nice -n 10 python3 $T/naming_batch/respell_batch.py prep $D/KIT.tsv $KITS/$k 2>&1 | tail -2 | cut -c1-300
for a in $(cat $D/rows.txt); do p=$(ls rebuild/src/compiled/*/*/*_$a.cpp); [ -f $3/$a.cpp ] || { echo "## no text $a"; exit 1; }; tr -d '\r' < $3/$a.cpp > $p; done
git diff --stat -- rebuild | tail -1
H=; [ -f $D/HAND.tsv ] && H="--hand $D/HAND.tsv"
nice -n 10 python3 $T/naming_batch/respell_batch.py build $D/KIT.tsv $KITS/$k --kit-id $k --model $D/MODEL.tsv $H 2>&1 | tail -8 | cut -c1-900; cat $KITS/$k/LEFT.tsv | cut -c1-300 | head -40; echo "-- FINDINGS"; head -20 $KITS/$k/FINDINGS.tsv 2>/dev/null; echo "## BUILD END $(date -u +%T)"
