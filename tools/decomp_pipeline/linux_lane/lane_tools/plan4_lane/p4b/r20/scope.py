import json,re,collections,glob
S='/tmp/claude-0/s/998039617953/scratchpad'
inv=json.load(open('inv.json'))
rec=json.load(open(S+'/census/out/census/_obj_rec.json'))
B=S+'/wt_p4b20/rebuild/candidates/manual/naming/plan5/assign/b/'
rows=[]
for fn in sorted(glob.glob(B+'D5b*.tsv')):
    for l in open(fn):
        f=l.rstrip('\n').split('\t')
        if f[0]=='address' or f[3]!='CCountedPointer<>': continue
        rows.append(f)
def T(sym):
    m=re.search(r'\?\$CCountedPointer@(.+?)@@@@',sym)
    return m.group(1) if m else None
kinds=collections.Counter(); out=open('scope.tsv','w')
for f in rows:
    a=f[0]; self=f[8]; st=T(self)
    bs=[(r,s) for r,s in inv.get(a,[]) if r!=a]
    cand=collections.defaultdict(list)
    for r,s in bs:
        t=T(s) if 'CCountedPointer' in s else None
        cand[t].append('%s:%s'%(r,rec.get(r,{}).get('status')))
    real={t:v for t,v in cand.items() if t and 'Unproven' not in t}
    if not bs: k='nobinder'
    elif len(real)==1: k='one_real'
    elif len(real)>1: k='multi_real'
    else: k='placeholder_only'
    kinds[k]+=1
    out.write('\t'.join([a,k,self,json.dumps({str(t):v for t,v in cand.items()})])+'\n')
print(len(rows),kinds)
