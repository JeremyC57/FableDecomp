"""req.py OBJ SYMSUBSTR ADDR : the function against Fable.exe at ADDR: bytes outside relocations, and every call target by name (self_symbols / reloc_bindings)"""
import os,sys,struct
S=os.environ['S']; src=open(S+'/keep/ED6/cmp3.py').read(); A=sys.argv[:]; exec(src[:src.index('\nimport re')])
E=open(os.environ.get('FABLE_EXE') or next(p for p in (S+'/Fable.exe',S+'/wine/Fable.exe') if os.path.exists(p)),'rb').read(); pe=struct.unpack_from('<I',E,0x3c)[0]; n=struct.unpack_from('<H',E,pe+6)[0]; op=struct.unpack_from('<H',E,pe+20)[0]; SE=[struct.unpack_from('<IIII',E,pe+24+op+40*i+8) for i in range(n)]
def rd(va,n):
    r=va-0x400000
    for vs,v,rs,rp in SE:
        if v<=r<v+rs: return E[rp+r-v:rp+r-v+n]
T={}
for f in ('self_symbols','reloc_bindings'):
    for l in open(S+'/wt_ed2/rebuild/oracles/%s.tsv'%f,encoding='latin1'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1: T.setdefault(q[1] if f=='self_symbols' else q[0],set()).add(q[0] if f=='self_symbols' else q[1])
F=funcs(A[1])
for s,v in F.items():
    if A[2] not in s: continue
    print(s[:90],'selection/info',v[0] if not isinstance(v[0],(bytes,bytearray)) else ''); b=next(x for x in v if isinstance(x,(bytes,bytearray))); R=next(x for x in v if isinstance(x,(list,tuple,dict))); va=int(A[3],16); r=rd(va,len(b)); m=set()
    for o,name in (R.items() if isinstance(R,dict) else R):
        m|=set(range(o,o+4)); w=struct.unpack_from('<I',r,o)[0]; rel=(va+o+4+w)&0xffffffff; adds=T.get(name,set()); print('   ',hex(o),name[:70],'retail rel %08x abs %08x'%(rel,w),'OK' if '%08x'%rel in adds or '%08x'%w in adds else 'tables: %s'%sorted(adds)[:3])
    print('   bytes',len(b),'EQUAL' if all(b[i]==r[i] for i in range(len(b)) if i not in m) else 'DIFFER at %s'%[hex(i) for i in range(len(b)) if i not in m and b[i]!=r[i]][:6])
