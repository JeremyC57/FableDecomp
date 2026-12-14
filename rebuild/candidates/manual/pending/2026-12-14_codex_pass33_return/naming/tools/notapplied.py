# notapplied.py : $S/naming/top/NOT_APPLIED.tsv = plan.py's not_applied.tsv + every finished group's DROPPED.tsv
import os,glob
S=os.environ['S']; out=['unit\taddress\treason']
out+=open(S+'/naming/data/not_applied.tsv').read().splitlines()[1:]
for f in sorted(glob.glob(S+'/naming/g*/DROPPED.tsv')):
    g=f.split('/')[-2]
    for l in open(f).read().splitlines()[1:]:
        a,u,w=l.split('\t',2); out.append(f'{u}\t{a}\t{g}: {w}')
os.makedirs(S+'/naming/top',exist_ok=True); open(S+'/naming/top/NOT_APPLIED.tsv','w').write('\n'.join(out)+'\n'); print(len(out)-1,'units not applied')
