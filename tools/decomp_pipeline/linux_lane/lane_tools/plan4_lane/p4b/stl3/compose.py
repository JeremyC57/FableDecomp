# compose.py : P4B_STL3 = respell_batch's kit ($D/out) + the GScratchBuffer thunk (P4B_T9F) + T3_ADD + README; writes $S/p4b/kits/P4B_STL3
import os, shutil
S=os.environ['S']; D=S+'/p4b/stl3'; K=S+'/p4b/kits/P4B_STL3'; T=S+'/p4b/kits/P4B_T9F'
if os.path.exists(K): shutil.rmtree(K)
shutil.copytree(D+'/out', K, ignore=shutil.ignore_patterns('_work'))
ADV='rebuild/candidates/manual/pending/2026-12-15_plan3/P4B_STL3'
fl=open(K+'/FILES.tsv').read().rstrip('\n').split('\n')
for l in open(T+'/FILES.tsv').read().splitlines()[1:]:
    q=l.split('\t'); src=f'{T}/stage/{q[0]}'; dst=f'{K}/stage/{q[0]}'; os.makedirs(os.path.dirname(dst),exist_ok=True); shutil.copy(src,dst)
    q[3]=f'{ADV}/stage/{q[0]}'; fl.append('\t'.join(q))
fl=[l.replace('pending/2026-12-15_plan3/P4B_STL3/','pending/2026-12-15_plan3/P4B_STL3/') for l in fl]
open(K+'/FILES.tsv','w').write('\n'.join(fl)+'\n')
def app(name, skip_header=True):
    src=open(f'{T}/{name}').read().splitlines()[1:]
    p=f'{K}/{name}'; cur=open(p).read().rstrip('\n').split('\n') if os.path.exists(p) and open(p).read().strip() else [open(f'{T}/{name}').read().splitlines()[0]]
    open(p,'w').write('\n'.join(cur+src)+'\n')
for n in ('OWNERS.tsv','OPTION_S.tsv','DATUM_WITNESSES.tsv','ORACLE_EDITS.tsv','LEAFEQ.tsv'): app(n)
open(K+'/EXPECTED_MOVES.tsv','a').write('0122a9f0\tsplit_unknown\tagree_std\n')
shutil.copy(D+'/T3_ADD.tsv', K+'/T3_ADD.tsv')
os.makedirs(K+'/logs',exist_ok=True)
for f in ('rows.tsv','STL3.tsv','MAP.tsv','build.log'): shutil.copy(f'{D}/{f}', f'{K}/logs/{f}')
if os.path.exists(D+'/README.md'): shutil.copy(D+'/README.md', K+'/README.md')
print(open(K+'/OWNERS.tsv').read().count('\n')-1,'owners;', len(fl)-1,'files')
