# round2.py : the second-round set. Rows = plan.py eligible (PHASE=2: cited + PDB-proven uncited) minus every row a group already
# carries (notes/GATES.tsv) minus rows dropped for reasons a second try cannot change (PK, LINK, VFTABLE, TEST, GRADE, NOT_SAME).
# Rows dropped for NAME or TRACKER reasons are tried again (the GameCODA one-source lines exist now; partners have landed).
# Writes data/excl_round2.txt for mega.py.
import os,glob
S=os.environ['S']; D=S+'/naming/data/'
el=[l.split('\t')[1] for l in open(D+'eligible.tsv').read().splitlines()]
done=set(); hard=set(); soft=set()
for g in glob.glob(S+'/naming/g[0-9][0-9]'):
    p=g+'/notes/GATES.tsv'
    if os.path.exists(p): done|=set(l.split('\t')[0] for l in open(p).read().splitlines()[1:])
    p=g+'/DROPPED.tsv'
    if os.path.exists(p):
        for l in open(p).read().splitlines()[1:]:
            q=l.split('\t')
            (soft if q[2].startswith(('NAME','TRACKER','MULTI')) else hard).add(q[0])
done|={'006ca400','00784260','00890a20','00784690','00890a80'}
ex=done|(hard-soft)
open(D+'excl_round2.txt','w').write('\n'.join(sorted(ex))+'\n')
print(len(el),'eligible;',len(done),'applied;',len(hard-soft),'hard drops;',len([a for a in el if a not in ex]),'rows for round 2')
