import sys; ARG=sys.argv[1:]; sys.argv=sys.argv[:1]
from sstate import *
from callcls import F,CA,SI,cat
IP=pickle.load(open(ME+'/work/proven_iptr.pkl','rb'))
snm=collections.defaultdict(set)
for nm,k,rs in SH:
    for a in rs: snm[a].add(nm)
def newname(a):
    if a in snm:
        for nm in snm[a]:
            s=state(a,nm)
            pr=PV.get(('SH2',a)) or PV.get(('DDgen',a)) or PV.get(('D1',a)) or PV.get(('DD',a))
            n=s[1] or (pr[3].split(' ;')[0].strip() if pr and pr[3].startswith(('?','_','@')) else '')
            if n and s[0] not in('open',): return n
    return None
PD={p.split('.')[0] for p in os.listdir(ME+'/patches')}
def patched(r):
    k=[]
    for t in('dtor','iptr','shared'):
        if os.path.exists(ME+'/patches/%s.%s.diff'%(r,t)): k.append(t)
    if os.path.exists(ME+'/rows/%s.cpp'%r): k.append('row')
    return k
def info(q):
    i=int(q[0]); rw=CA[i][5].split(); a,x,p=q[3],q[4],q[5]
    return dict(i=i,cat=cat(q),a=a,x=x,p=p,rows=rw,pr=[r for r in rw if patched(r)],b=[r for r in rw if who(r).startswith('B')],nn=newname(a) if a else None,k=CA[i][0])
if __name__=='__main__':
    c=collections.Counter(); 
    for q in F:
        d=info(q); tgt=d['nn'] and bl(d['nn'])==bl(d['x']); full=len(d['pr'])==len(d['rows']); ok='T' if tgt else 'F' if full else 'p' if d['pr'] else '-'
        c[d['cat'],ok]+=1
        if d['cat'] in ARG and ok in ('p','-'):
            D=dem([d['x'],d['p']]); sh=lambda s:re.sub(r'\b(class|struct|enum|__thiscall|__cdecl|public:|union|private:|protected:) ','',s)[:90]
            print(d['i'],d['a'],who(d['a'])[:7] if d['a'] else '','X',sh(D[d['x']]),'| P',sh(D[d['p']]),'| new',(d['nn'] or '')[:50],'|',' '.join(r+('*' if r in d['pr'] else '')+('B' if r in d['b'] else '')+('N' if who(r)=='NE4' else '') for r in d['rows'][:7]),len(d['rows']),d['k'][:12])
    print(c)
