import json,re
S='/tmp/claude-0/s/998039617953/scratchpad'
r=json.load(open(S+'/census/out/census/_obj_rec.json'))
full={}
for l in open(S+'/wt_p4b20/ghidra_out/fablewin_obj_functions.tsv',errors='replace'):
    f=l.split('\t'); full.setdefault(f[0].replace('/','\\').split('\\')[-1].lower(),f[0])
sc={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open('scope20.tsv')}
pin={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open('pin20.tsv')}
def ordn(a,t): return re.search(re.escape(t)+r':(?:fw|egod)(\d+)',sc[a][4]).group(1)
rows=[]
def add(a,t,kind,kof=''):
    p=pin[a]; m=re.match(r'([0-9a-f]{8}):(\d+)-([0-9a-f]{8}):(\d+)',p[5]); lo,ilo,hi,ihi=m.groups()
    nph,nfree=sc[a][3].split('/')
    rows.append([a,t,kind,full[sc[a][2]],lo,ilo,hi,ihi,ordn(a,t),nph,nfree,kof,r[lo]['pdb_spelling'],r[hi]['pdb_spelling']])
for a in '00403cb0 00641e70 006fad10 0071ee70 007e7130 009f0990 00ae4c90'.split(): add(a,sc[a][4].split(':')[0],'single')
for a in '004d76b8 00718900 00447d50 006eec90 00834da0 00a29bc0'.split(): add(a,pin[a][4],'pinned')
for l in open('gaps20.tsv'):
    f=l.rstrip('\n').split('\t')
    if f[0]!='geq': continue
    xs=f[5].split(); ts=f[6].split()
    for i,(x,t) in enumerate(zip(xs,ts)): add(x,t,'guess','%d of %d'%(i+1,len(xs)))
ts=[x[1] for x in rows]; assert len(ts)==len(set(ts)), ts
o=open('b/plan.tsv','w'); [o.write('\t'.join(x)+'\n') for x in rows]
print(len(rows))
