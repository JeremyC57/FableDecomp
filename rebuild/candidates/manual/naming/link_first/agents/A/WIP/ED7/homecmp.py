"""homecmp.py STAGE ROWS.. : each function that the new object has and HEAD's has not (or with another size): its home in self_symbols / reloc_bindings, and whether the copy is equal to Fable.exe there; without a home the sizes of the copies in the lp5 objects"""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0]); from lib7 import *
st=os.path.abspath(sys.argv[1]); H={}
for n,i,j in(('reloc_bindings.tsv',0,1),('self_symbols.tsv',1,0)):
    for l in open(W+'rebuild/oracles/'+n,encoding='latin1'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1 and q[i]: H.setdefault(q[i],set()).add(q[j].lower().replace('0x','').zfill(8))
need={}
for a in sys.argv[2:]:
    o=funcs(st+'/oh/%s.obj'%a) if os.path.exists(st+'/oh/%s.obj'%a) else {}; n=funcs(st+'/on/%s.obj'%a)
    for k,v in n.items():
        if k in o and o[k][1:]==v[1:]: continue
        r=[]
        for h in H.get(k,()):
            ok=any(x[0]==k for x in own(st+'/on/%s.obj'%a,h)); r.append(h+(' EQUAL' if ok else ' DIFFERENT (home has %s)'%C().get(h,{}).get('Source','no row')[-40:]))
        if not r: need.setdefault(k,[]).append((a,len(v[1])))
        print(a,len(v[1]),'sel',v[0],k[:150],'|',' '.join(r) or 'no home')
