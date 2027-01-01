"""noaddr.py DIR : functions without an address that the row's own functions or class tables reach; are their bytes (relocations masked) in Fable.exe?"""
import os,sys,struct,re,collections
S=os.environ['S']; D=sys.argv[1]; s=open(S+'/keep/ED6/UI/tab.py').read(); sys.argv=['x',D]; exec(s[:s.index('\nfor l in open(D')])
E=open(next(p for p in (os.environ.get('FABLE_EXE') or '',S+'/Fable.exe',S+'/wine/Fable.exe') if p and os.path.exists(p)),'rb').read()
H=set()
for f,i in (('self_symbols',1),('reloc_bindings',0)):
    for l in open(S+'/wt_ed2/rebuild/oracles/%s.tsv'%f,encoding='latin1'): H.add(l.rstrip('\n').split('\t')[i])
memo={}; out=collections.defaultdict(list)
for a in open(D+'/rows').read().split():
    p=D+'/on/obj/%s.obj'%a; F=funcs(p); fwd={k:{x for _,x in v[2]} for k,v in F.items()}; st=[k for k in F if F[k][0]==1 or k in leaf(a)]+list(dat(p)); s_=set(st); t=list(st)
    while t:
        for y in fwd.get(t.pop(),()):
            if y not in s_: s_.add(y); t.append(y)
    for k in s_:
        if k in F and F[k][0]!=1 and k not in H:
            b=bytes(F[k][1]); key=(k,b,tuple(o for o,_ in F[k][2]))
            if key not in memo:
                pat=b''; m={o+j for o,_ in F[k][2] for j in range(4)}
                pat=b''.join(b'.' if i in m else re.escape(b[i:i+1]) for i in range(len(b))); memo[key]=[x.start() for x in re.finditer(pat,E,re.S)][:6] if len(b)-len(m)>=6 else None
            out[key].append(a)
n=collections.Counter()
for (k,b,_),r in sorted(out.items(),key=lambda x:-len(x[1])):
    h=memo[(k,b,_)]; c='too short' if h is None else 'not in Fable.exe' if not h else '%s hits'%(len(h)); n[c.split()[0] if h is None or not h else 'found']+=1; print('\t'.join((c,str(len(b)),str(len(r)),' '.join(r[:6]),k[:170])))
print('#',dict(n))
