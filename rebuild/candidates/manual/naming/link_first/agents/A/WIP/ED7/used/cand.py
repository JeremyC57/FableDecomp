"""cand.py KIT : lays every draft of account C for the kit's rows down as trial stages (cA=mech, cB=drafts, cC=mended, cD=inc trees); a stage holds the draft under the row's path of today"""
import csv,glob,os,sys,shutil
sys.path.insert(0,os.environ['KEEP']); kit=sys.argv[1]; sys.argv=sys.argv[:1]
from lib7 import *
R=W+'rebuild/candidates/manual/naming/link_first/agents/C/state/COPY_RESEARCH/'
rows=[r['row'] for r in csv.DictReader(open(K7+'used/KITS.tsv'),delimiter='\t') if r['kit']==kit]
B=L7+'w/used/'+kit+'/'
for a in rows:
    src=C()[a]['Source']; cur=open(W+'rebuild/src/compiled/'+src,errors='replace').read(); seen=[cur]; out=[]
    c=sorted(glob.glob(R+'**/*%s.cpp'%a,recursive=True),key=lambda p:('mended' not in p,p)); i=0
    for p in c:
        t=open(p,errors='replace').read()
        if t in seen: continue
        seen.append(t); i+=1; q=B+'c%d/rebuild/src/compiled/%s'%(i,src); os.makedirs(os.path.dirname(q),exist_ok=True); shutil.copy(p,q); out.append('c%d=%s'%(i,p[len(R):].replace('root/tmp1/cp/','')))
    print(a,' ; '.join(out) or 'no draft')
