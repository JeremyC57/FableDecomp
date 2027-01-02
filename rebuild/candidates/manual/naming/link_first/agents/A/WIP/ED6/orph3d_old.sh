#!/bin/bash
# orph3d.sh KIT : gate step 3d's proof (kit/orphan_check.py) on wt_ed2 with the kit's edits standing: the deleted lines out of reloc_bindings.tsv, the kit's NOHOME_BOOK.tsv in nohome_copies.tsv. Both tables are put back.
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED2.env; cd $W; K=$1; KD=$KITS/$K; O=$L/o3_$K; mkdir -p $O; B=rebuild/oracles/reloc_bindings.tsv; NH=rebuild/oracles/nohome_copies.tsv; TB=$L/kit_$K/extra/TABLE_CHANGES.tsv; [ -f $TB ] || TB=$KD/TABLE_CHANGES.tsv
source $S/wine/env.sh > /dev/null; export S FABLE_ROOT=$W WINEPREFIX=$S/wine/prefix FABLE_VC71_VS2003=$S/wine/vc71rtm_vs2003
git show HEAD:rebuild/oracles/self_symbols.tsv > $O/self_symbols_head.tsv; git show HEAD:$B > $O/reloc_bindings_head.tsv
python3 - $TB $B $KD/NOHOME_BOOK.tsv $L/kit_$K/extra/NOHOME_BOOK.tsv $NH <<'P'
import sys,os
g={tuple(l.split('\t')[1:3]) for l in open(sys.argv[1],encoding='utf-8') if l.startswith('delete\t')}; b=open(sys.argv[2],encoding='utf-8',newline='').read().split('\n')
n=[l for l in b if tuple(l.split('\t')[:2]) not in g]; n=n[:-1]+['\t'.join(l.rstrip('\n').split('\t')[1:4]) for l in open(sys.argv[1],encoding='utf-8') if l.startswith('add\t')]+n[-1:]; open(sys.argv[2],'w',encoding='utf-8',newline='').write('\n'.join(n)); print('lines now',len(n),'before',len(b),'deletes',len(g))
p=next((x for x in sys.argv[3:5] if os.path.exists(x)),None)
if p:
    a=open(p,encoding='utf-8').read().split('\n')[1:]; t=open(sys.argv[5],encoding='utf-8',newline='').read(); open(sys.argv[5],'w',encoding='utf-8',newline='').write(t.rstrip('\n')+'\n'+'\n'.join(x for x in a if x)+'\n'); print('booked',len([x for x in a if x]))
P
nice -n 10 python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/orphan_check.py $KD $O $O/self_symbols_head.tsv $O/reloc_bindings_head.tsv $(cat $KD/rows.txt | tr -d '\r') $(awk -F'\t' 'NR>1&&$1!=""{print $1}' $KD/OWNERS.tsv | tr '\n' ' ') > $O/run.log 2>&1; echo "orphan_check rc $?"; tail -3 $O/run.log | cut -c1-250; cat $O/ORPHANS.tsv | cut -c1-200 | head -8
git checkout -q -- $B $NH; git status --porcelain -- rebuild/oracles
