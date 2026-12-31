"""trycure.py VARIANT ROW... : trial cure of used copies that differ from their home by the optimisation that stands where the headers are read (list $L/used_copies.tsv of FullDecomp's research/used_copies).
VARIANT move   : the '#pragma optimize("s", on)' lines that stand before the last #include go behind it.
VARIANT speed / size : '#pragma optimize("t"/"s", on)' before the first #include, and "", on (or the row's own pragma lines) behind the last one.
Compiles the row as it stands and the changed text to $L/try, one compile at a time; compares the row's own function (must be the same) and every used differing pair with Fable.exe at the home (samebytes.check). Writes nothing into the tree;
the changed text is $L/try/VARIANT/ROW.cpp."""
import os,sys,re,subprocess,collections
W=os.environ['W'];LT=W+'/tools/decomp_pipeline/linux_lane/lane_tools';os.chdir(W);sys.path[:0]=[LT+'/naming_batch',W+'/tools/decomp_pipeline',os.environ['KEEP']]
import census_pairs as CP, samebytes as SB
HC=SB.HC; ent=CP.catalog(W); L=os.environ["L"]; var=sys.argv[1] if len(sys.argv)>1 else ""; P=collections.defaultdict(list)
for l in list(open(os.environ.get('PAIRS',L+'/used_copies.tsv')))[1:]:
    q=l.rstrip('\n').split('\t'); P[q[1]].append((q[0],q[2],q[3],q[4]))
SELF={q[0]:q[1] for l in open('rebuild/oracles/self_symbols.tsv',errors='replace') for q in [l.rstrip('\n').split('\t')] if len(q)>1}
fl=lambda kv:[f for f in kv.get('CompilerFlags','').split() if f not in('/O2','/Oy','/W3')]
def comp(src,o,kv):
    os.makedirs(os.path.dirname(o),exist_ok=True)
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['timeout',os.environ.get('TC_TIMEOUT','300'),'nice','-n','10','python3','-I',LT+'/c32x/fx/cc.py',src,o]+fl(kv),capture_output=True,text=True); return os.path.exists(o) or (r.stdout+r.stderr)[-200:]
RESET='#pragma optimize("", on)\n'; ST={'d':RESET,'t':RESET+'#pragma optimize("t", on)\n','s':RESET+'#pragma optimize("s", on)\n'}
def change(s,var):
    """var = header state + end state. k: as in the row; d: the command line's; t / s: speed / size. Non-template inline functions take the state where they are defined, templates the state at the end of the file."""
    h,e=var; inc=[m for m in re.finditer(r'^[ \t]*#[ \t]*include.*\n(?:#endif.*\n)*',s,re.M)]; t=s if s.endswith('\n') else s+'\n'
    if h!='k':
        if not inc: return None
        end=inc[-1].end(); pr=[m for m in re.finditer(r'^#pragma optimize\((.*?)\).*\n',t,re.M) if m.start()<inc[-1].start()]
        if h=='d' and not pr: return None
        t=t[:end]+(ST['d'] if h!='d' else '')+''.join(m[0] for m in pr)+t[end:]
        for m in reversed(pr): t=t[:m.start()]+t[m.end():]
        if h!='d': i=re.search(r'^[ \t]*#[ \t]*include',t,re.M).start(); t=t[:i]+'#pragma optimize("%s", on)\n'%h+t[i:]
    if e!='k': t+=ST[e]
    return t
def fn(p,f):
    o=HC.Obj(p); e=[(v,sc) for nm,v,sc,ty,cl in o.sym.values() if nm==f and sc>0]
    if len(e)!=1: return None
    v,sc=e[0]; s=o.sec[sc-1]; c=bytearray(o.d[s[4]:s[4]+s[3]]); rl=[]
    import struct
    for k in range(s[7]):
        a,si,t=struct.unpack_from('<IIH',o.d,s[5]+10*k); nm=re.sub(r'\?A0x[0-9a-f]{8}','?A0x0',o.sym[si][0]); rl.append((a,t,'$' if re.match(r'\$|__real|\?\?_C@|_\$|\$',nm) else nm))
    return bytes(c),rl
def one(a,var):
    """-> (own same?, cured, pairs, [(home, function, why)]) or a text"""
    kv=ent[a]; src='rebuild/src/compiled/'+kv['Source']; s=open(src,errors='surrogateescape').read(); t=change(s,var)
    if t is None: return 'no place'
    d=L+'/try/'+var; os.makedirs(d,exist_ok=True); n='%s/%s.cpp'%(d,a); open(n,'w',errors='surrogateescape').write(t); old='%s/try/head/%s.obj'%(L,a)
    r=os.path.exists(old) or comp(src,old,kv)
    if r is not True: return 'HEAD FAIL '+r
    r=comp(n,d+'/%s.obj'%a,kv)
    if r is not True: return 'FAIL '+r
    lf=re.search(r'^// Leaf: (\?\S+)',s,re.M); f=(lf and lf[1]) or SB.leaf(int(a,16)) or SELF.get(a); x=f and fn(old,f)
    if not x: return 'OWN NOT READ'
    res=[(h,g,SB.check(d+'/%s.obj'%a,int(h,16),g)) for h,g,b,w in P[a]]; bad=[y for y in res if y[2] not in('SAME','no definition')]
    return x==fn(d+'/%s.obj'%a,f),len(res)-len(bad),len(res),bad
if __name__=='__main__':
    tot=collections.Counter(); V=var.split(',')      # trycure.py kd,dd,sk ROW... : every variant of the list; the best one with the own function unchanged is printed
    for a in sys.argv[2:]:
        best=None; al=[]
        for v in V:
            r=one(a,v); al.append('%s %s'%(v,'%s%d'%('' if r[0] else 'OWN CHANGED ',r[1]) if isinstance(r,tuple) else r[:60]))
            if isinstance(r,tuple) and r[0] and (best is None or r[1]>best[1][1]): best=(v,r)
            if best and best[1][1]==best[1][2]: break
        tot['rows']+=1
        if not best: print(a,'NONE',' ; '.join(al)); continue
        v,r=best; tot['pairs']+=r[2]; tot['cured']+=r[1]; tot['clean']+=r[1]==r[2]; print(a,'best %s: %d of %d'%(v,r[1],r[2]),'|',' ; '.join(al))
        for h,g,x in r[3]: print('   ',h,g[:70],'|',x[:110])
        sys.stdout.flush()
    print(dict(tot))
