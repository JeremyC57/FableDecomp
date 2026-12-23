"""Independent check of the generated order: the `ret N` of the retail function in every slot against the argument bytes of the PDB type that the generator puts there (classes by value left out)."""
import sys; sys.path.insert(0,'/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/research/RS3/tools')
from block import *; import capstone,random
cs=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
def argbytes(s,t):
    T=ty(s); r,c,cst,cc,al=T.mf(t); n=0
    k,b=T.rec(al); cnt=T.u(b) if hasattr(T,'u') else 0
    import struct; n_=struct.unpack_from('<I',b)[0]; a=struct.unpack_from('<%dI'%n_,b,4)
    for x in a:
        if x<0x1000: 
            if x==0: return None
            n+= 8 if x in(0x41,0x13,0x23,0x76,0x77) else 4
        else:
            k=T.rec(x)[0]
            if k in(0x1002,0x1507): n+=4
            elif k==0x1001:
                y=T.u(T.rec(x)[1])
                if y<0x1000 or T.rec(y)[0] in(0x1002,0x1507): n+=4
                else: return None
            else: return None
    # a class returned by value: hidden pointer
    if r>=0x1000:
        q=r
        if T.rec(q)[0]==0x1001: q=T.u(T.rec(q)[1])
        if q>=0x1000 and T.rec(q)[0] in(0x1504,0x1505,0x1506): n+=4
    return n
def rets(a):
    p=int(a,16); far=p
    for i in cs.disasm(pe.read(p,6000),p):
        if i.mnemonic[0]=='j' and i.op_str.startswith('0x'):
            t=int(i.op_str,16)
            if i.mnemonic=='jmp' and not p<=t<p+6000: return None
            if t<p+6000: far=max(far,t)
        elif i.mnemonic=='jmp': return None
        if i.mnemonic=='ret' and i.address>=0: return int(i.op_str,16) if i.op_str else 0
    return None
if __name__=='__main__':
    k=C.Counter(); bad=[]; seen=set(); all_=[]; tab={t['retail_address'] for t in R('TABLES.tsv')}
    for sc in PRIM:
        n=cxx(sc); o=n and RVT(n)
        if not o or not any('%08x'%a in tab for a in PRIM[sc]): continue
        for x in o:
            if not x['rec'] or x['addr']=='00bfea08' or isinstance(x['rec'][3],tuple) or x['rec'][2]=='__vecDelDtor' or (x['addr'],x['name']) in seen: continue
            seen.add((x['addr'],x['name']))
            try: w=argbytes(x['set'],x['rec'][3])
            except Exception as e: k['type not read']+=1; continue
            g=rets(x['addr'])
            if w is None or g is None: k['not comparable']+=1; continue
            k['equal' if w==g else 'differs']+=1; all_.append((n,x['k'],x['addr'],x['name'],w,g))
            if w!=g: bad.append((n,x['k'],x['addr'],x['name'],w,g,x['row']))
    print(dict(k)); [print(b) for b in bad[:25]]
    # the check finds a wrong order: give every slot the type of its neighbour
    random.seed(5); s=random.sample(all_,20); 
    for q in s: print('CASE',*q)
    m=C.Counter('found' if a[4]!=b[5] else 'same size' for a,b in zip(all_,all_[1:]) if a[0]==b[0]); print('neighbour types swapped:',dict(m))
