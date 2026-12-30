# mkt2.sh : t2 = the reading tree with the kit's names in reloc_bindings.tsv (HAND.tsv, old lines of the respelled addresses out)
S=SCRATCH; L=$S/lanes/CB3; H=$S/wt_cb3_t; X=$L/ne1; cd $X; rm -rf t2; mkdir -p t2/rebuild/oracles; for e in $H/* $H/.git; do [ $(basename $e) = rebuild ] || ln -s $e t2/; done; for e in $H/rebuild/*; do [ $(basename $e) = oracles ] || ln -s $e t2/rebuild/; done; for e in $H/rebuild/oracles/*; do [ $(basename $e) = reloc_bindings.tsv ] || ln -s $e t2/rebuild/oracles/; done
python3 - <<'P'
import re
X='SCRATCH/lanes/CB3/ne1/'; H='SCRATCH/wt_cb3_t/'; I='SCRATCH/lanes/CB3/in/C_NENGINE_1/'
hand=[l.split('\t') for l in open(I+'HAND.tsv').read().split('\n')[1:] if l.count('\t')>2]
new={q[2]:q[3] for q in hand}; old={(q[1],q[3]) for q in hand}
o=[]
for l in open(H+'rebuild/oracles/reloc_bindings.tsv',encoding='latin1').read().split('\n'):
    q=l.split('\t')
    if len(q)>1 and (q[0],q[1]) in old and (q[0].startswith('??1?$CCountedPointer@VCVillageTask') ): continue
    if q[0]=='??0CLipSyncFrameData@@QAE@ABV0@@Z': q[1]='00a4a870'; l='\t'.join(q)
    if q[0] in new: continue
    o.append(l)
while o and not o[-1]: o.pop()
for a,b in(('Patrol','0065e1d6'),('PickCrops','0065e219'),('Horn','0065e2db'),('Base','0065e684')): new['??1?$CCountedPointer@VCVillageTask%s@@@@QAE@XZ'%a]=b
for s,a in sorted(new.items()): o.append('%s\t%s\tkit'%(s,a))
open(X+'t2/rebuild/oracles/reloc_bindings.tsv','w',encoding='latin1').write('\n'.join(o)+'\n'); print(len(new),'names')
P
