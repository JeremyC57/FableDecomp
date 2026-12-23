"""copies2.py [objdir] [out.pkl]: names/copies.py corrected.
Every copy of a landed row's function in another object against the row's own code. Three things are different from copies.py:
 - a reference to a name private to the file (static, section symbol, jump table, unwind table) is compared by the CONTENT it leads to
   (bytes from the offset on, and what those bytes refer to), not by '<class number>' alone; a jump inside the function by its offset;
 - the hash of an anonymous namespace (?A0x<8 hex>) and the running number of a file-private name are taken out;
 - for each copy: does the row's own function lead to it inside the object (reach), selection (strong / pick-any), section flags.
Verdicts: equal / other spelling (same bytes, every differing name bound to one retail address) / other names / other bytes."""
import os,struct,collections as C,hashlib,sys,re,pickle
S=os.environ['S']; D=(sys.argv[1] if len(sys.argv)>1 and __name__=='__main__' else S+'/lanes/LK2/lp4/obj').rstrip('/')+'/'
O=S+'/lanes/LK2/out4/'
def load():
    need=C.defaultdict(set); home={}
    for i,l in enumerate(open(O+'cut/cut.tsv',errors='replace')):
        w=l.rstrip('\n').split('\t')
        if i and w[2]=='function' and len(w[3].split())==1: need[w[0]].add(w[1]); home[w[1]]=w[3]; need[w[3]].add(w[1])
    self_=C.defaultdict(list)
    par={}
    for l in open(S+'/lanes/LK2/lp4/rows.tsv'):
        w=l.rstrip('\n').split('\t')
        if w[1]=='thin' and w[4]: par[w[0]]=w[4].split(',')[0]
    for l in open(S+'/lanes/LK2/lp4/self.tsv',errors='replace'):
        a,n=l.rstrip('\n').split('\t')[:2]
        ob=a
        while ob in par and par[ob]!=ob: ob=par[ob]
        self_[ob].append(n); 
    return need,home,self_,par
A0=re.compile(rb'\?A0x[0-9a-f]{8}'); NUM=re.compile(rb'\$\d+$')
def norm(m): return NUM.sub(b'$N',A0.sub(b'?A0x',m))
class Ob:
    def __init__(s,p):
        b=s.b=open(p,'rb').read(); ns,_,ps,n=struct.unpack_from('<HIII',b,2); st=ps+18*n
        nm=lambda x: b[st+struct.unpack('<I',x[4:])[0]:].split(b'\0',1)[0] if x[:4]==b'\0\0\0\0' else x.rstrip(b'\0')
        s.N={}; s.sel={}; s.assoc=C.defaultdict(set); s.ext={}; s.per=C.defaultdict(list); s.syms=[]; s.stat=[]; i=0
        while i<n:
            o=ps+18*i; v,sc,t,c,a=struct.unpack_from('<IhHBB',b,o+8); m=nm(b[o:o+8]); s.N[i]=(m,sc,v,c)
            if sc>0 and c==3 and v==0 and a and m[:1]==b'.':
                num,sl=struct.unpack_from('<HB',b,o+18+12); s.sel[sc]=sl
                if sl==5: s.assoc[num].add(sc)
            if sc>0 and c==2: s.ext.setdefault(m,(sc,v)); s.per[sc].append(v); s.syms.append((sc,v,m))
            if sc>0 and c==3 and t==0x20: s.stat.append((sc,v,m)); s.per[sc].append(v)
            i+=1+a
        s.sec=[struct.unpack_from('<8sIIIIIIHHI',b,20+40*k) for k in range(ns)]
        s.memo={}
    def rel(s,k):
        h=s.sec[k-1]
        return [struct.unpack_from('<IIH',s.b,h[5]+10*i) for i in range(h[7])] if not h[8]==0 or h[7] else []
    def size(s,k): return s.sec[k-1][3]
    def data(s,k):
        h=s.sec[k-1]; return s.b[h[4]:h[4]+h[3]] if h[4] else b'\0'*h[3]
    def end(s,k,v): return min([x for x in s.per[k] if x>v] or [s.size(k)])
    def body(s,k,v,e,depth=0):
        """bytes with the address fields out, and what each address field leads to"""
        raw=s.data(k); d=bytearray(raw[v:e]); T=[]
        for a,si,ty in s.rel(k):
            if v<=a<e:
                q=s.N[si]; w=min(4,len(d)-(a-v)); ad=struct.unpack_from('<I',raw,a)[0] if a+4<=len(raw) else 0; d[a-v:a-v+w]=b'\0'*w
                T.append((a-v,ty,s.what(q,ad,ty,k,v,e,depth)))
        return bytes(d),T
    def what(s,q,ad,ty,k,v,e,depth):
        m,sc,sv,c=q
        if c!=3 and c!=6: return norm(m).decode('latin1')+('+%x'%ad if ad else '')
        if ty==0x14: ad=0 if ad==0 else ad
        off=sv+ad
        if sc==k and v<=off<=e: return '<self+%x>'%(off-v)
        if sc<=0 or depth>3: return '<private>'
        key=(sc,off)
        if key not in s.memo:
            s.memo[key]='<cycle>'; bd,T=s.body(sc,min(off,s.size(sc)),s.size(sc),depth+1)
            s.memo[key]='<%s:%s>'%(s.sec[sc-1][0].rstrip(b'\0').decode(),hashlib.md5(bd+repr([(a,t,re.sub(r'<cycle>','<self>',x)) for a,t,x in T]).encode()).hexdigest()[:10])
        return s.memo[key]
    def reach(s,roots):
        seen=set(); todo=[s.ext[r][0] for r in roots if r in s.ext]
        while todo:
            k=todo.pop()
            if k in seen: continue
            seen.add(k); todo+=s.assoc[k]
            for a,si,ty in s.rel(k):
                q=s.N[si]
                if q[1]>0: todo.append(q[1])
        return seen
def one(ob,need,self_):
    p=D+ob+'.obj'
    if not os.path.exists(p): return []
    o=Ob(p); R=[]; r=o.reach([x.encode('latin1') for x in self_.get(ob,())])
    # all references by name inside the object
    refd=set()
    for k in range(1,len(o.sec)+1):
        if o.sec[k-1][0][:6] in(b'.debug',b'.drect'): continue
        for a,si,ty in o.rel(k):
            q=o.N[si]
            if q[1]>0 and q[1]!=k: refd.add((q[0]))
    for sc,v,m in o.syms:
        n=m.decode('latin1')
        if n not in need[ob]: continue
        bd,T=o.body(sc,v,o.end(sc,v))
        while bd and bd[-1] in(0x90,0xcc): bd=bd[:-1]
        R.append((n,ob,bd,tuple(T),o.sel.get(sc,0) if o.sec[sc-1][9]&0x1000 else 0,'row' if sc in r else 'copy' if m in refd else 'none',o.sec[sc-1][9]))
    return R
if __name__=='__main__':
    need,home,self_,par=load(); A=C.defaultdict(dict)
    for ob in sorted(need):
        for n,o_,bd,T,sel,re_,fl in one(ob,need,self_): A[n][o_]=(bd,T,sel,re_,fl)
    pickle.dump((dict(A),home,dict(self_),par),open(sys.argv[2] if len(sys.argv)>2 else S+'/research/RS4/work/all.pkl','wb'))
    print(len(A),'names',sum(map(len,A.values())),'definitions')
