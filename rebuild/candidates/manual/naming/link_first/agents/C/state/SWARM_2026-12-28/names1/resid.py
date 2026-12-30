"""resid.py KIT : RESIDUAL_ADD.txt for the delete lines that no respelling of a row carries (TABLE_ADD.tsv and the lines held back): the same proof as respell_batch.residual_ok, on the tree of the pre-check (its HEAD, its P.pkl).
A symbol gets a line only when every landed row whose text holds the name has census pairs and none binds (symbol, address). Rows without an entry: printed, they need their own proof (OWN below: address of the row -> how it was proven)."""
import sys; sys.path.insert(0,'.')
import re,os,subprocess,pickle,csv,collections
S=os.environ['S']+'/'; A=S+'lanes/ahead/'; T=A+'t'; K=sys.argv[1]; I=S+'swarm/names1/in/'+K+'/'
sh=lambda a:subprocess.run(a,capture_output=True,text=True,cwd=T).stdout
P=pickle.load(open(A+'P.pkl','rb')); P=P[0] if isinstance(P,tuple) else P
from base import ent
src2a={'rebuild/src/compiled/'+v['Source']:k for k,v in ent.items()}
rows=set(open(I+'rows.txt').read().split()); own=dict(l.rstrip('\n').split('\t',1) for l in open(I+'RESIDUAL_OWN.tsv')) if os.path.exists(I+'RESIDUAL_OWN.tsv') else {}
todo=[l.rstrip('\n').split('\t')[:2] for l in open(A+'log/%s.census.txt'%K)] if os.path.exists(A+'log/%s.census.txt'%K) else []
W=os.environ.get('W',S+'wt_coord')+'/'; pats={}; M={}
for x,tg in todo:
    d=sh(['llvm-undname',x]).strip().splitlines(); m=(re.search(r'(\w+)::(~?\w+)\(',d[-1]) or re.search(r'(\w+)::(\w+)$',d[-1])) if d else None
    M[x]=m; pats[x]=r'\b%s::%s\b'%(m[1],m[2]) if m else re.escape(x)
hit=collections.defaultdict(list); U=sorted(set(pats.values())); first=re.compile('|'.join(U).encode()); each=[(u,re.compile(u.encode())) for u in U]
for root,base in ((T+'/','rebuild/src/compiled'),(W,'rebuild/tests')):       # one pass over the sources of the pre-check's tree and the tests of the head
    for r,ds,fs in os.walk(root+base):
        for f in fs:
            b=open(r+'/'+f,'rb').read()
            if first.search(b): [hit[u].append((r+'/'+f)[len(root):]) for u,c in each if c.search(b)]
out=[]; op=0
for x,tg in todo:
    m=M[x]; h=hit[pats[x]]
    s=[y for y in h if y.startswith('rebuild/src/') and src2a.get(y) not in rows]; t=[y for y in h if y.startswith('rebuild/tests/')]
    b=[y for y in s if src2a.get(y) and (x,tg) in {tuple(q) for q in P.get(src2a[y],[])}]; n=[y for y in s if not src2a.get(y) or src2a[y]+'#self' not in P]
    open_=[y for y in n if src2a.get(y) not in own]
    if b or open_: op+=1; print('OPEN',x[:110],tg,'binds',[src2a[y] for y in b],'no census',[src2a.get(y,y) for y in open_]); continue
    out.append('%s\t%s: the text census greps `%s`, which also matches %d other landed rows and %d tests; the object census (census cache pairs at HEAD) shows none of those rows binds this spelling at 0x%s'%(x,'respell_batch','%s::%s'%(m[1],m[2]) if m else '?::?',len(s),len(t),tg.upper())+''.join('; row 0x%s has no census entry: %s'%(src2a[y].upper(),own[src2a[y]]) for y in n))
open(I+'RESIDUAL_ADD.txt','w').write(''.join(l+'\n' for l in out)); print('symbols',len(todo),'proven',len(out),'open',op,'sources in the catalogs',len(src2a))
