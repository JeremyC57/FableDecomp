#!/bin/bash
# cuttest.sh KIT.. : uc_count.py with the old cut of names at 140 characters against the present one, on the built objects of the kits (new and HEAD)
S=SCRATCH; cd $S; export S CENSUS_CACHE=$S/census/cache W=$S/wt_cb3_t FABLE_ROOT=$S/wt_cb3_t PYTHONPATH=$S/lanes/CB1/t:$S/research/gs LEAFHOMES=$S/research/gs/leafhomes.tsv PYTHONDONTWRITEBYTECODE=1 FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe" L=$S/research/gs
for K in "$@"; do T=$S/swarm/tmp/cut/$K; D=$(ls -d $S/lanes/C*/b/$K/_work/obj | head -1); mkdir -p $T/h $T/n; for f in $D/*.obj; do b=$(basename $f .obj); a=${b%%.*}; case $b in *.head) ln -sfn $f $T/h/$a.obj;; *.new) ln -sfn $f $T/n/$a.obj;; esac; done; ls $T/n | cut -c1-8 > $T/rows
for v in h n; do unset KITBOOK KITSELF; [ $v = n ] && export KITBOOK=$S/codex_review/kits/$K KITSELF=$S/codex_review/kits/$K/SELF_SYMBOLS.tsv; (cd $W; for t in uc_count uc_count_cut; do nice timeout 280 python3 $S/research/gs/$t.py --all $T/$v $T/rows > $T/$v.$t 2>$T/$v.$t.err; done); done
python3 - $T $K <<'E'
import sys
T,K=sys.argv[1:]; key=lambda l:(l.split('\t')[0],l.split('\t')[-1])
for t in('uc_count_cut','uc_count'):
    h,n=[[l for l in open(f'{T}/{v}.{t}').read().split('\n') if l.count('\t')>=5] for v in'hn']; old={key(l) for l in h}; new=[l for l in n if 'DIFF' in l and key(l) not in old]
    print(K,t,'lines',len(h),len(n),'names over 140:',sum(len(key(l)[1])>140 for l in n),'NEW differing',len(new)); [print('   ',l[:300]) for l in new[:8] if t=='uc_count']
E
done
