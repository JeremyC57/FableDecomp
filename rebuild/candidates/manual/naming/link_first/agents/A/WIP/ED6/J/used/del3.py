"""del3.py k/n OUT [OBJDIR ROWLIST] : copies (not the row's own function) that destroy or give memory back, against Fable.exe at the home, by what is done in the end.
Effects of a function = what it calls, with destructors / delete helpers / container clean-up followed into (object: the copy in the object, else Fable.exe's): FREE, VIRT (call through a table), else the address.
Output: kind (missing / nohome), row, function, home, missing effects, effects of the copy, used from the row's own function"""
import sys,os; a0=sys.argv; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); from show import *; from scan import LEAF,T,BY,ah
DL=re.compile(r'\?\?1|\?\?_[GED]|\?DeleteData@|\?_?_?_?M?_?[Dd]estroy|\?\?\$_?_?_?[Dd]estroy|\?_M_erase@|\?_?M?_?clear@|\?deallocate@|\?DeallocateMemory@|\?ReleaseData@|\?UnassignString@|\?_M_empty|\?_M_set_ptr')
FREE={'00bfea14','00bfe9bc'}|T.get('_free',set())|T.get('??3@YAXPAX@Z',set())|T.get('??_V@YAXPAX@Z',set()); FN={'_free','??3@YAXPAX@Z','??_V@YAXPAX@Z','??3@YAXPAXI@Z'}
IND=re.compile(r'ptr \[(e[a-ds][xip])|^e[a-ds][xip]$'); hc={}; raw={}
def isdl(z): return any(DL.match(n) for n in BY.get(z,()))
def hcalls(z):
    if z not in raw:
        try: L,seen=flen(int(z,16)); o=[]
        except Exception: raw[z]=None; return None
        for p in sorted(seen):
            i=seen[p]
            if i.mnemonic=='call' or i.mnemonic=='jmp':
                m=re.fullmatch(r'0x([0-9a-f]+)',i.op_str)
                if m:
                    v=int(m[1],16)
                    if i.mnemonic=='jmp' and int(z,16)<=v<int(z,16)+L: continue
                    o.append('%08x'%v)
                elif i.mnemonic=='call' and IND.search(i.op_str): o.append('VIRT')
                elif i.mnemonic=='call': o.append(i.op_str)
        raw[z]=o
    return raw[z]
def heff(z,st=()):
    if z in hc: return hc[z]
    if z in st: return frozenset()
    r=set(); c=hcalls(z)
    if c is None: return None
    for x in c:
        if x in FREE: r.add('FREE')
        elif re.fullmatch(r'[0-9a-f]{8}',x) and isdl(x): r|=heff(x,st+(z,)) or set()
        else: r.add(x)
    if not st: hc[z]=frozenset(r)
    return frozenset(r)
def oeff(o,f,st=()):
    if f in st: return set()
    d,R,sc,v=o.code(f); r=set(); rel=[p for p,_,_ in R]
    for p,(n,w,s2,c),t in R:
        if t!=20:
            if p>=2 and d[p-2:p]==b'\xff\x15': r.add(n)
            continue
        if s2==sc and ah(n) not in o.fn: continue
        k=ah(n); z=min(T[k]) if T.get(k) else None
        if n in FN or z in FREE: r.add('FREE')
        elif (DL.match(k) or z and isdl(z)) and k in o.fn: r|=oeff(o,k,st+(f,))
        elif z and isdl(z): r|=heff(z) or set()
        elif DL.match(k): r.add('OPEN:'+k)
        else: r.add(z or k)
    for i in M.MD.disasm(d,0):
        if i.mnemonic in('call','jmp') and IND.search(i.op_str) and not any(i.address<=p<i.address+i.size for p in rel): r.add('VIRT')
    return r
def main():
    k,n=map(int,a0[1].split('/')); D=a0[3]+'/' if len(a0)>3 else S+'/lanes/LK2/lp5/obj/'
    L=(open(a0[4]).read().split() if len(a0)>4 else sorted(x[:-4] for x in os.listdir(D) if x.endswith('.obj')))[k::n]; F=open(a0[2],'w'); cn=collections.Counter()
    for a in L:
        b=open(D+a+'.obj','rb').read()
        if b'??3@YAXPAX' not in b and b'_free\0' not in b and b'??_V@' not in b and b'??1' not in b and b'??_G' not in b: continue
        o=Ob(D+a+'.obj'); own=LEAF.get(a); rs=None
        for f in o.fn:
            if f==own: continue
            try: d,R,sc,v=o.code(f); dl=DL.match(f) or any(x[0] in FN for _,x,_ in R)
            except Exception: cn['not read']+=1; continue
            if not dl: continue
            cn['copies']+=1; e=oeff(o,f); hs=sorted(T.get(f,()))
            if hs:
                H=[(h,heff(h)) for h in hs]; H=[(h,x) for h,x in H if x is not None]
                if not H: cn['home not read']+=1; continue
                h,x=min(H,key=lambda q:len(q[1]-e)); ms=x-e
                if not ms: cn['same effects']+=1; continue
                kd='missing'; cn['missing']+=1
            else:
                if 'FREE' not in e or not re.match(r'\?\?_[GE]|\?DeleteData@',f): cn['no home, other']+=1; continue
                if e!={'FREE'}: cn['no home, destroys']+=1; continue
                kd='nohome'; h=''; ms=(); cn['no home, only FREE']+=1
            if rs is None: rs=o.reach(own) if own in o.fn else {}
            u='?' if own not in o.fn else 'used' if sc in rs else 'no'
            F.write('\t'.join((kd,a,f,h,' '.join(nm(x)[:80] if re.fullmatch(r'[0-9a-f]{8}',x) else x for x in sorted(ms)),' '.join(nm(x)[:60] if re.fullmatch(r'[0-9a-f]{8}',x) else x for x in sorted(e)),u))+'\n')
    F.close(); print('END',len(L),dict(cn))
if __name__=='__main__': main()
