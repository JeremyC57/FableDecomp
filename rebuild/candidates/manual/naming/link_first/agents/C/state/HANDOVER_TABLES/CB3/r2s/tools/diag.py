import pickle,os,re,collections,sys
S=os.environ['S']; R=S+'/research/RS2/work/'
import pdbtypes
P=pdbtypes.T()
d=pickle.load(open(R+'db.pkl','rb')); T=d['tables']; tr=pickle.load(open(R+'truth.pkl','rb')); real=pickle.load(open(R+'real.pkl','rb')); st=pickle.load(open(R+'sites.pkl','rb'))
W=S+'/wt_gen/'
def tcls(t):  # ??_7A@N@@6B.. -> N::A
    m=re.match(r'\?\?_7((?:[^?@]\w*@|\?A0x\w+@)+)@6B',t)
    if not m: return None
    return '::'.join('`anon`' if x.startswith('?A0x') else x for x in reversed(m.group(1).split('@')[:-1]))
def bnames(b): return [re.sub(r'\b(public|protected|private|virtual)\b','',x).strip() for x in re.split(r',(?![^<]*>)',b)] if b else []
def look(D,name,ns):
    p=ns.split('::')[:-1] if '::' in ns else []
    name=name.lstrip(':')
    while True:
        q='::'.join(p+[name])
        if q in D: return q
        if not p: return None
        p=p[:-1]
def chain(D,c):
    out=[]; todo=[c]
    while todo:
        x=todo.pop(0)
        if x in out: continue
        out.append(x)
        for b in bnames(D[x]['bases']):
            q=look(D,b,x); todo.append(q) if q else out.append('?'+b)
    return out
def pchain(c):
    r=P.cls(c); out=[c]
    if not r: return out
    for b,_ in r[0]:
        for x in pchain(b):
            if x not in out: out.append(x)
    return out
if __name__=='__main__':
    g=collections.Counter(); gt=collections.defaultdict(set); fl=collections.Counter(); ncls=collections.Counter()
    for t,x in T.items():
        c=tcls(t); rt=real.get(t,(None,))[0]; rc=tcls(rt) if rt else None
        for o in x['emit']:
            v=x['verdict'][o][0]
            if v=='right': continue
            D=st[o]; k=c if c and c in D else next((q for q in D if q.split('::')[-1]==(c or '?').split('::')[-1]),None)
            if not k: g[('no definition found',t)]+=1; continue
            ch=chain(D,k); pc=pchain(rc.replace('`anon`::','') if rc else '')
            a=[z.split('::')[-1] for z in ch]; b=[z.split('::')[-1] for z in pc]
            loc=lambda q:'row' if q not in D or D[q]['file']=='<stdin>' else os.path.basename(D[q]['file'])
            rel='chain as PDB' if a==b else 'chain differs'
            key=(rel,'own class: '+('row' if loc(k)=='row' else 'header'),'bases: '+','.join(sorted({'row' if loc(q)=='row' else 'header' for q in ch[1:]})))
            fl[key]+=1; gt[key].add(t)
            if a!=b: ncls[(' < '.join(a[1:]) or '-',' < '.join(b[1:]))]+=1
    for k,v in fl.most_common(): print(v,len(gt[k]),k)
    print(); [print(v,k) for k,v in ncls.most_common(60)]
    print([ (v,k) for k,v in g.items()][:20])
