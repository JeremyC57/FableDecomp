# homechk.sh KIT LANE KITDIR OBJDIR: gate step 7d's home_change.py --report on the kit (home_change.py of FullDecomp-C)
S=SCRATCH; L=$S/lanes/CD2; source $L/ht.sh; export S L FABLE_EXE; K=$1; A=$L/$2; D=$3; O=$4; M=$A/out/measure.tsv
git -C $S/wt_gen show origin/FullDecomp-C:tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/home_change.py > $L/tools/home_change.py
python3 - $K $A $O $M <<'P'
import sys,os,re,glob
K,A,O,M=sys.argv[1:]; W=os.environ['S']+'/lanes/CD2/tree/rebuild/'; slf={}
for l in open(W+'oracles/self_symbols.tsv',errors='replace'):
    q=l.split('\t'); slf[q[0]]=q[1]
HD=os.environ['L']+f'/in/{K}/HAND.tsv'
for l in (open(HD) if os.path.exists(HD) else ()):      # the name in HEAD's object where the self line has another
    q=l.rstrip('\n').split('\t')
    if q[0]==q[3]: slf[q[0]]=q[1]
nm=dict(l.rstrip('\n').split('\t')[:2] for l in open(A+'/names.tsv')); o=open(M,'w'); n=0
for r in open(os.environ['L']+f'/in/{K}/rows.txt').read().split(): o.write('\t'.join([r,f'{A}/obj/h/{r}.obj',f'{O}/{r}.obj',slf.get(r,nm[r]),nm[r]])+'\n'); n+=1
print(n,'rows measured')
P
cd $L/tree; PYTHONPATH=$LT/coordinator/kit:$LT/coordinator:$LT/naming_batch python3 $L/tools/home_change.py --report $D $M; echo "home_change rc $?"
