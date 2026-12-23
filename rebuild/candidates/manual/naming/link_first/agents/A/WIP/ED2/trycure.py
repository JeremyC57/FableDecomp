"""trycure.py VARIANT ROW... : trial cure of used copies that differ from their home by the optimisation that stands where the headers are read (list $L/used_copies.tsv of FullDecomp's research/used_copies).
VARIANT move   : the '#pragma optimize("s", on)' lines that stand before the last #include go behind it.
VARIANT speed / size : '#pragma optimize("t"/"s", on)' before the first #include, and "", on (or the row's own pragma lines) behind the last one.
Compiles the row as it stands and the changed text to $L/try, one compile at a time; compares the row's own function (must be the same) and every used differing pair with Fable.exe at the home (samebytes.check). Writes nothing into the tree;
the changed text is $L/try/VARIANT/ROW.cpp."""
import os,sys,re,subprocess,collections
W=os.environ['W'];LT=W+'/tools/decomp_pipeline/linux_lane/lane_tools';os.chdir(W);sys.path[:0]=[LT+'/naming_batch',W+'/tools/decomp_pipeline',os.environ['KEEP']]
import census_pairs as CP, samebytes as SB
HC=SB.HC; ent=CP.catalog(W); L=os.environ['L']; var=sys.argv[1]; P=collections.defaultdict(list)
for l in list(open(L+'/used_copies.tsv'))[1:]:
    q=l.rstrip('\n').split('\t'); P[q[1]].append((q[0],q[2],q[3],q[4]))
fl=lambda kv:[f for f in kv.get('CompilerFlags','').split() if f not in('/O2','/Oy','/W3')]
def comp(src,o,kv):
    os.makedirs(os.path.dirname(o),exist_ok=True)
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['timeout','300','nice','-n','10','python3','-I',LT+'/c32x/fx/cc.py',src,o]+fl(kv),capture_output=True,text=True); return os.path.exists(o) or (r.stdout+r.stderr)[-200:]
def change(s,var):
    inc=[m for m in re.finditer(r'^[ \t]*#[ \t]*include.*\n(?:#endif.*\n)*',s,re.M)]
    if not inc: return None
    pr=[m for m in re.finditer(r'^#pragma optimize\((.*?)\).*\n',s,re.M) if m.start()<inc[-1].start()]
    end=inc[-1].end()
    if var=='move':
        if not pr: return None
        t=s[:end]+''.join(m[0] for m in pr)+s[end:]
        for m in reversed(pr): t=t[:m.start()]+t[m.end():]
        return t
    o='t' if var=='speed' else 's'; b='#pragma optimize("%s", on)\n'%o; own=''.join(m[0] for m in pr) or '#pragma optimize("", on)\n'
    t=s[:end]+own+s[end:]
    for m in reversed(pr): t=t[:m.start()]+t[m.end():]
    i=re.search(r'^[ \t]*#[ \t]*include',t,re.M).start(); return t[:i]+b+t[i:]
def fn(p,f):
    o=HC.Obj(p); e=[(v,sc) for nm,v,sc,ty,cl in o.sym.values() if nm==f and sc>0]
    if len(e)!=1: return None
    v,sc=e[0]; s=o.sec[sc-1]; c=bytearray(o.d[s[4]:s[4]+s[3]]); rl=[]
    import struct
    for k in range(s[7]):
        a,si,t=struct.unpack_from('<IIH',o.d,s[5]+10*k); nm=o.sym[si][0]; rl.append((a,t,'$' if re.match(r'\$|__real|\?\?_C@|_\$|\$',nm) else nm))
    return bytes(c),rl
if __name__=='__main__':
    tot=collections.Counter()
    for a in sys.argv[2:]:
        kv=ent[a]; src='rebuild/src/compiled/'+kv['Source']; s=open(src,errors='surrogateescape').read(); t=change(s,var)
        if t is None: print(a,'no place for',var); continue
        d=L+'/try/'+var; os.makedirs(d,exist_ok=True); n='%s/%s.cpp'%(d,a); open(n,'w',errors='surrogateescape').write(t)
        old='%s/try/head/%s.obj'%(L,a); r=os.path.exists(old) or comp(src,old,kv)
        if r is not True: print(a,'HEAD FAIL',r); continue
        r=comp(n,d+'/%s.obj'%a,kv)
        if r is not True: print(a,'FAIL',r); tot['fail']+=1; continue
        lf=re.search(r'^// Leaf: (\?\S+)',s,re.M); f=(lf and lf[1]) or SB.leaf(int(a,16)); own=fn(old,f)==fn(d+'/%s.obj'%a,f) if f and fn(old,f) else None
        res=[(h,g,b,w,SB.check(d+'/%s.obj'%a,int(h,16),g)) for h,g,b,w in P[a]]; ok=sum(x[4] in('SAME','no definition') for x in res); tot['rows']+=1; tot['own']+=own is True; tot['pairs']+=len(res); tot['cured']+=ok; tot['clean']+=own is True and ok==len(res)
        print(a,'own same' if own else 'OWN NOT READ' if own is None else 'OWN CHANGED','cured %d of %d'%(ok,len(res)))
        for h,g,b,w,x in res:
            if x not in('SAME','no definition'): print('   ',h,g[:70],'|',x[:160])
        sys.stdout.flush()
    print(dict(tot))
