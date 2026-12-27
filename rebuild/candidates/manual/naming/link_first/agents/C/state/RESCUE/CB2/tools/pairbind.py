"""pairbind.py KIT.. : a symbol that a kit's files newly call must not already be bound to another address in the landed rebuild/oracles/reloc_bindings.tsv.
MOVED (main, 2026-12-27) instead of STOP only when the name goes from a wrong home to the right one inside the kit; all must hold for every old address:
 1. every user (column 3) of (symbol, old address) is a row of the kit whose own pairs.tsv line replaces the symbol by the name that the old home gets, at the old address
 2. the old home is a row of the kit and HAND0.tsv renames it; the new home is a row of the kit and HAND0.tsv gives it exactly this symbol
 3. no census file of a row outside the kit holds the symbol (whole cache, the shared one and the lane's own)
PB_R = other folder in place of r/KIT (tests of this script)."""
import sys,subprocess,collections,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'
t=subprocess.run(['git','-C',S+'wt_cb2_g','show','origin/FullDecomp-C:rebuild/oracles/reloc_bindings.tsv'],capture_output=True,check=True).stdout.decode()
B=collections.defaultdict(set); U=collections.defaultdict(set)
for l in t.splitlines():
    p=l.split('\t')
    if len(p)>2 and p[0].startswith('?'): B[p[0]].add(p[1]); U[p[0],p[1]].add(p[2])
def addends(R,row,sym):   # DIR32 addends that the row's own trial object gives the symbol inside code; a thin row is read in the object of the row whose file it includes
    import re,struct
    f=R+'/e/%s.cpp'%row
    if not os.path.exists(f): return set()
    m=re.findall(r'^#include "[^"]*_([0-9a-f]{8})\.cpp"',open(f,errors='replace').read(),re.M); o=R+'/e/%s.obj'%(m[0] if m else row)
    if not os.path.exists(o): return set()
    d=open(o,'rb').read(); n,=struct.unpack_from('<H',d,2); st,ns=struct.unpack_from('<II',d,8); stb=st+18*ns; r=set()
    def nm(q):
        if d[q:q+4]==b'\0\0\0\0':
            x=stb+struct.unpack_from('<I',d,q+4)[0]; return d[x:d.index(b'\0',x)].decode('latin1')
        return d[q:q+8].rstrip(b'\0').decode('latin1')
    for s in range(n):
        h=20+40*s; rp,rr=struct.unpack_from('<II',d,h+20); nr,=struct.unpack_from('<H',d,h+32); fl,=struct.unpack_from('<I',d,h+36)
        if not fl&0x20: continue
        for j in range(nr):
            of,sy,ty=struct.unpack_from('<IIH',d,rr+10*j)
            if ty==6 and nm(st+18*sy)==sym: r.add(struct.unpack_from('<i',d,rp+of)[0])
    return r
def census(sym):   # rows whose census files hold the symbol; a failing search raises
    r=set()
    for d in (S+'census/cache',L+'cens/census/cache'):
        q=subprocess.run(['grep','-rlF','--',sym,d],capture_output=True,text=True,env=dict(os.environ,LC_ALL='C'))
        if q.returncode>1: raise SystemExit('PAIRBIND census search failed: '+q.stderr[:200])
        r|={os.path.basename(f)[:8] for f in q.stdout.split('\n') if f}
    return r
def why(sym,new,old,rows,pairs,hand):   # '' = all conditions hold
    kit=set(rows); h=[q for q in hand if q[0]==old and len(q)>3 and q[3]==old and q[1]!=q[2] and q[2]!=sym]   # its own line; the name it has at HEAD may be a made-up one
    if old not in kit or not h: return 'the old home %s is no row of the kit that HAND0.tsv renames'%old
    if len({q[2] for q in h})>1: return 'the old home %s has more than one own line with different new names in HAND0.tsv'%old
    if new not in kit or not any(q[0]==new and q[2]==sym for q in hand): return 'the new home %s is no row of the kit that gets the name in HAND0.tsv'%new
    us=U[sym,old]
    if not us: return 'no user listed'
    for u in sorted(us):
        if u not in kit: return 'user %s is outside the kit'%u
        if not any(p[0]==u and p[1]==sym and p[2]==h[0][2] and p[3]==old for p in pairs): return 'user %s keeps the name'%u
    out=census(sym)-kit
    if out: return 'census files of rows outside the kit hold the name: '+' '.join(sorted(out)[:10])
    return ''
for k in sys.argv[1:]:
    n=m=0; R=os.environ.get('PB_R') or L+'r/'+k
    try: pairs=[l.split('\t') for l in open(R+'/pairs.tsv').read().splitlines()]
    except OSError: print(k,'no pairs.tsv'); continue
    rows=open(R+'/in.txt').read().split() if os.path.exists(R+'/in.txt') else []
    hand=[q for q in (l.split('\t') for l in open(R+'/HAND0.tsv').read().splitlines()) if len(q)>2] if os.path.exists(R+'/HAND0.tsv') else []
    P=[p for p in pairs if len(p)>3]
    for p in P:
        if p[2] in B and p[3] not in B[p[2]]:
            ad=[(o,int(p[3],16)-int(o,16)) for o in sorted(B[p[2]])]; ad=[q for q in ad if q[1] and q[1] in addends(R,p[0],p[2])]
            if ad: print('ADDEND',k,p[0],p[2][:90],'%s is the bound %s + %d, and the object refers to the symbol with this addend'%(p[3],*ad[0])); continue
            w=[x for x in (why(p[2],p[3],o,rows,P,hand) for o in sorted(B[p[2]])) if x]
            if w: print('PAIRBIND STOP',k,p[0],p[2][:90],p[3],'landed',*sorted(B[p[2]]),'|',w[0]); n+=1
            else: print('MOVED',k,p[2],'from',*sorted(B[p[2]]),'to',p[3],'users before:',*sorted(x for o in B[p[2]] for x in U[p[2],o])); m+=1
    print(k,'moved',m); print(k,len(pairs),'pairs,',n,'stops')
