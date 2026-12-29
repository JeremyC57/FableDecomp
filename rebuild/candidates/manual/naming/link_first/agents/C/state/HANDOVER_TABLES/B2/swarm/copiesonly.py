#!/usr/bin/env python3
r"""copiesonly.py: does a row need a new own-object test? (RULES.md, "Added 21:55", points 1 to 5). Read-only on all inputs, compiles nothing.
  python3 copiesonly.py ROWS HEADSRC KITSRC HEADOBJ KITOBJ [CATALOG_EDITS.tsv|-] [TESTS.tsv|-] [--tables TREE] [--hand HAND.tsv] [--all]
ROWS      first word of each line = address, or the addresses joined by commas
HEADSRC   folder with ROW.cpp, or a tree (rebuild/src/compiled); KITSRC folder with ROW.cpp. A thin row's host .cpp comes from the same place, else from HEAD
HEADOBJ, KITOBJ  ROW.obj (or ROW.new.obj / ROW.head.obj)
CATALOG_EDITS  without it (or with -) no row can be COPIES_ONLY: point 3 is not compared; a kit without flag changes gives the table with its header line only
TESTS     lines "ROW PASS"; fills column 3
--tables  tree of the home tables, the catalog and Fable.exe's names; without it: HEADSRC when it is a tree, lanes/CD2 -> lanes/CD2/tree, else wt_cb3_t.  It must stand at the kit's base
#pragma pack, comment, init_seg and the like are not free under point 2, nor is a switch that the row's own text uses.
--hand    names that the kit gives (owner, old, new, target); without it KITSRC/../HAND.tsv. A line counts only where Fable.exe's own field has that target
--self    the kit's SELF_SYMBOLS.tsv (or SELF_ADD.tsv): its lines with Unwind@ADDRESS mark rows as unwind funclets, as the tree's self_symbols.tsv does
--all     every reason of a row (joined by " || "), not only the first of each point
--retail  only the comparison of each row's own function in KITOBJ with Fable.exe (HEAD's objects are not read; give any folder): EQUAL / DIFFERS / NAME_UNKNOWN; exit 1 unless every row is EQUAL
lane 3: copiesonly.py in/KIT/rows.txt $S/wt_cb3_t in/KIT/src nv/vtp/KIT/h nv/vtp/KIT/n in/KIT/CATALOG_EDITS.tsv
lane 4: copiesonly.py LANE/rows.txt LANE/head LANE/src LANE/obj/h LANE/obj/n in/KIT/CATALOG_EDITS.tsv --hand in/KIT/HAND.tsv
Output, tab separated: address, NAME_ONLY | COPIES_ONLY | TEST_NEEDED, point 5 (pass / not run / the word of the table), reason; last line on stderr: counts. Exit 0 = the run is complete.
Takes the shared lock of the tree it reads (head3, head4 or census) itself: put no exclusive one around it.
Point 1, 4: names and homes from mech.py; own(), copies(), used() of owncheck.py and ev() of mech.py must agree with the field-by-field comparison here, which adds what they leave out
(unused copies' data targets, EH tables, strings, targets with a C name). NAME_ONLY: rd() and norm() of lanes/CD2/d4/nameonly.py. TEST_NEEDED whenever something cannot be compared.
Not seen: text of shared headers (a change there that alters no object), whether a flag table is complete, whether the test is any good, a wrong line in the home tables."""
import sys,os,re,io,glob,struct,tempfile,shutil,contextlib,collections
S='SCRATCH'
def opts():
    A=sys.argv[1:];O={'--tables':None,'--hand':None,'--self':None};al='--all' in A;global RETAIL;RETAIL='--retail' in A;A=[a for a in A if a not in('--all','--retail')]
    for k in O:
        if k in A:i=A.index(k);O[k]=os.path.abspath(A[i+1]);del A[i:i+2]
    if len(A)<5 or len(A)>7:sys.exit(__doc__)
    A=[a if a=='-' or i==0 and not os.path.exists(a) else os.path.abspath(a) for i,a in enumerate(A)]+['-']*(7-len(A))
    T=O['--tables'] or (A[1] if os.path.isdir(A[1]+'/rebuild/oracles') else S+'/lanes/CD2/tree' if '/lanes/CD2/' in A[1]+'/' else S+'/wt_cb3_t')
    global SELFF;SELFF=O['--self']
    return A,T,O['--hand'] or os.path.dirname(A[2].rstrip('/'))+'/HAND.tsv',al
A,TREE,HANDF,ALL=opts()
if not os.environ.get('CO_ENV'):
    real=os.path.realpath(TREE);lk='census' if 'wt_census' in real or 'wt_coord' in real else 'head4' if '/CD2/' in real+'/' else 'head3'
    os.execvp('flock',['flock','-s',S+'/lanes/%s.lock'%lk,'bash','-c','. %s/cr/tmp1/cps/env.sh; export W="$1" FABLE_ROOT="$1" FABLE_REPO="$1" CP_ENV=1 CO_ENV=1; shift; cd "$W" || exit 3; exec nice -n 19 python3 "$@"'%S,'x',TREE,os.path.abspath(__file__)]+A+['--tables',TREE,'--hand',HANDF]+(['--self',SELFF] if SELFF else [])+['--all']*ALL+['--retail']*RETAIL)
# --- the proven tools, run without work so that only their functions stay
def tool(path,argv):
    g={'__name__':'__tool__','__file__':path};old=sys.argv;sys.argv=[path]+argv
    try:
        with contextlib.redirect_stdout(io.StringIO()):
            try:exec(compile(open(path).read(),path,'exec'),g)
            except SystemExit:pass
    finally:sys.argv=old
    return g
OC=tool(S+'/cr/tmp1/cp/owncheck.py',[]);mech=OC['mech'];t,MM,mk,rd=mech.t,mech.M,mech.mk,mech.rd
tmp=tempfile.mkdtemp(prefix='copiesonly_',dir=S+'/swarm');os.makedirs(tmp+'/k');open(tmp+'/rows.txt','w').close();open(tmp+'/k/HAND.tsv','w').write('\n')
try:NO=tool(S+'/lanes/CD2/d4/nameonly.py',[os.path.relpath(tmp,S+'/lanes/CD2'),os.path.relpath(tmp+'/k',S+'/lanes/CD2/in')])
finally:shutil.rmtree(tmp)
hx=lambda v:'%08x'%(v&0xffffffff);LAB=re.compile(r'\$[A-Z]+\d+$');cut=lambda s:s if len(s)<150 else s[:147]+'...'
LIB=collections.defaultdict(set)
for q in (l.rstrip('\n').split('\t') for l in open(TREE+'/rebuild/oracles/library_signatures.tsv',errors='surrogateescape')):
    if len(q)>5 and re.fullmatch('[0-9a-f]{8}',q[0]):LIB[q[4]].add(q[0])      # library bodies and import thunks proven in the VC7.1 libraries
REV={h:n for T in(t,MM) for n,H in T.items() if not n.startswith(('??_C@','__real@','$')) for h in H}
def homes(n):return set(t.get(n,()))|MM.get(mk(n),set())|LIB.get(n,set())
def table(p):
    if p=='-' or not os.path.exists(p):return []
    return [l.rstrip('\r\n').split('\t') for l in open(p,errors='surrogateescape')]
HAND=collections.defaultdict(set)
for q in table(HANDF):
    if len(q)>3 and re.fullmatch('[0-9a-f]{8}',q[3].lower().replace('0x','')):HAND[q[0],q[2]].add(q[3].lower().replace('0x',''))
class Obj:
    """one object: sec[i]=(name,flags,bytes,[(place,type,symbol number)],selection,parent), sym[i]=(name,value,section,type,class,aux)"""
    def __init__(s,p):
        s.p=p;s.raw=NO['rd'](p);_,_,_,Q,Y=s.raw;s.sym={};i=0;sel={}
        for n,x,u in Y:
            v,sc,ty,cl,na=struct.unpack('<IhHBB',x);s.sym[i]=(n,v,sc,ty,cl,u);i+=1+na
            if cl==3 and na and sc>0 and v==0 and sc not in sel:sel[sc]=(u[14],struct.unpack_from('<H',u,12)[0])
        s.sec={k+1:(q[0].rstrip(b'\0').decode(),q[2],bytes(q[3]),[(a,ty,j) for a,j,ty in q[4]],)+(sel.get(k+1,(0,0)) if q[2]&0x1000 else (0,0)) for k,q in enumerate(Q)}
        s.size={k+1:q[1] for k,q in enumerate(Q)};s.defs=collections.defaultdict(list)
        for n,v,sc,ty,cl,u in s.sym.values():
            if sc>0 and not (cl==3 and n==s.sec[sc][0]):s.defs[sc].append((v,n,ty,cl))
        s.key={};cnt=collections.Counter()
        for k,q in s.sec.items():
            if q[0].startswith('.debug') or q[0]=='.sxdata':continue
            if q[4]==5:continue
            e=sorted(mk(n) for v,n,ty,cl in s.defs[k] if cl==2)
            s.key[k]=(q[0],)+tuple(e) if e else (q[0],'#%d'%cnt[q[0]]);cnt[q[0]]+=not e
        for k,q in s.sec.items():
            if q[4]==5 and not q[0].startswith('.debug') and q[0]!='.sxdata':c=(q[0],'of')+s.key.get(q[5],('?',));cnt[c]+=1;s.key[k]=c+('#%d'%cnt[c],)
        s.unit={v:k for k,v in s.key.items()}
        if len(s.unit)!=len(s.key):raise ValueError('two sections with the same symbols')
    def tgt(s,j):
        n,v,sc,ty,cl,u=s.sym[j]
        return ('in',s.key.get(sc,sc),v) if sc>0 and (cl==3 or LAB.match(n)) else ('abs',v) if sc==-1 else mk(n)
    def form(s,k):
        q=s.sec[k];return q[0],q[1],s.size[k],q[2],[(a,ty,s.tgt(j)) for a,ty,j in q[3]],sorted((v,'$' if LAB.match(n) else mk(n),ty,cl) for v,n,ty,cl in s.defs[k]),q[4]
    def isfn(s,k):return s.sec[k][0].startswith('.text') and any(cl==2 and ty==0x20 for v,n,ty,cl in s.defs[k])
    def isdef(s,n):return any(d[1]==n and d[3]==2 and s.isfn(k) and s.sec[k][4]==2 for k,D in s.defs.items() for d in D)
    def slots(s):
        """homes of ??_G copies through the class tables of the object (as in ev() of mech.py)"""
        H=collections.defaultdict(set)
        for k in s.sec:
            for v,n,ty,cl in s.defs[k]:
                if n[:4]=='??_7':
                    for h in homes(n):
                        for a,ty2,j in s.sec[k][3]:
                            d=mech.dw(int(h,16)+a-v) if a>=v else None
                            if d:H[s.sym[j][0].replace('??_E','??_G',1)].add(hx(d))
        return H
def at(o,k,base,own,H,seen,extra=lambda n:set()):
    """section k of o laid at address base of Fable.exe: all bytes and all targets. [] = equal; else the faults. seen collects the sections that were compared"""
    if (k,base) in seen:return []
    seen.add((k,base));nm,fl,b,R,_,_=o.sec[k];w=o.defs[k][0][1] if o.defs[k] else nm;L=[]
    if not b and o.size[k]:return ['%s: data without bytes (.bss), nothing to compare'%cut(w)]
    f=rd(base,len(b))
    if f is None or len(f)<len(b):return ['%s: no body in Fable.exe at %s'%(cut(w),hx(base))]
    m={i for a,_,_ in R for i in range(a,a+4)};d=next((i for i in range(len(b)) if i not in m and b[i]!=f[i]),None)
    if d is not None:return ['%s: byte %x is %02x, Fable.exe has %02x at %s'%(cut(w),d,b[d],f[d],hx(base+d))]
    for a,ty,j in R:
        n,v,sc,st,cl,_=o.sym[j];ad=struct.unpack_from('<I',b,a)[0];e=struct.unpack_from('<I',f,a)[0]
        if ty not in(6,20):L.append('%s at %x: relocation of type %d cannot be compared'%(cut(w),a,ty));continue
        tg=(e-ad+(base+a+4 if ty==20 else 0))&0xffffffff
        if sc==-1:
            if tg!=v:L.append('%s at %x: absolute %s, Fable.exe has %s'%(cut(w),a,n,hx(tg)))
            continue
        g=homes(n)|(H.get(n,set()) if sc>0 else set())|(H.get(n.replace('??_E','??_G',1),set()) if n[:4]=='??_E' else set())|extra(n)
        if own and n==own[0]:g=g|{own[1]}
        if g:
            if hx(tg) not in g:L.append('%s at %x: %s has home %s, Fable.exe goes to %s'%(cut(w),a,cut(n),'/'.join(sorted(g)[:2]),hx(tg)))
            elif sc>0 and re.match(r'__ehhandler\$|__unwindfunclet\$|__ehfuncinfo\$',n):L+=at(o,sc,(tg-v)&0xffffffff,own,H,seen,extra)   # 29 Dec: a known address does not end the comparison of an EH piece of this object
        elif n.startswith('??_C@') and hx(tg) in REV:L.append('%s at %x: string %s, but Fable.exe goes to the variable %s at %s'%(cut(w),a,cut(n),cut(REV[hx(tg)]),hx(tg)))   # e.g. CWideString::NullChar 0129a8e0 is not the literal L""
        elif sc>0 and (cl==3 or n.startswith(('??_C@','__real@'))):L+=at(o,sc,(tg-v)&0xffffffff,own,H,seen,extra)   # local label, EH table, string, constant: read at the place where Fable.exe goes
        else:L.append('%s at %x: %s has no home, Fable.exe goes to %s'%(cut(w),a,cut(n),hx(tg)))
    return L
# --- texts
def find(d,a):
    if os.path.exists(d+'/%s.cpp'%a):return d+'/%s.cpp'%a
    g=glob.glob(d+'/rebuild/src/compiled/%s/%s/*%s.cpp'%(a[:2],a[2:4],a));return g[0] if len(g)==1 else None
TOK=re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'',re.S)
def clean(p):
    x=open(p,'rb').read().decode('latin1').replace('\r\n','\n').replace('\r','\n');x=re.sub(r'\\[ \t]*\n','',x)
    return TOK.sub(lambda m:(' '+'\n'*m[0].count('\n')) if m[0][:2] in('//','/*') else m[0],x)
def expand(a,dirs,seen=()):
    p=next((q for q in (find(d,a) for d in dirs) if q),None)
    if not p:raise LookupError('no source of %s'%a)
    out=[]
    for l in clean(p).split('\n'):
        m=re.match(r'\s*#\s*include\s*["<]([^">]*\.cpp)[">]',l)
        if not m:out.append(l);continue
        h=re.search(r'([0-9a-f]{8})\.cpp$',m[1])
        if not h or h[1] in seen+(a,):raise LookupError('host %s cannot be found'%m[1])
        out+=['@host %s'%h[1]]+expand(h[1],dirs,seen+(a,))
    return out
def body(L):
    """[(text, conditions around it)] without the lines that may change, and the FABLE_ macros and pragmas that act on layout"""
    out=[];st=[];mac=collections.defaultdict(list);prag=[];ext=False
    for l in L:
        l=' '.join(l.split())
        if not l:continue
        if ext:ext=';' not in l;l=l.split(';',1)[1].strip() if not ext else ''
        if not l:continue
        m=re.match(r'#\s*(\w+)\s*(.*)',l)
        if m:
            d,r=m[1],m[2]
            if d in('if','ifdef','ifndef'):st.append((d+' '+r,));continue
            if d in('else','elif'):
                if st:st[-1]+=(d+' '+r,)
                continue
            if d=='endif':
                if st:st.pop()
                continue
            if d=='include':continue
            if d in('define','undef') and r.startswith('FABLE_'):mac[re.match(r'\w+',r)[0]].append((d,r));continue
            if d=='pragma':
                if not re.match(r'(optimize|inline_depth|inline_recursion|auto_inline|warning|once|function|intrinsic)\b',r):prag.append(r)
                continue
        elif re.match(r'extern template\b',l):
            ext=';' not in l;l=l.split(';',1)[1].strip() if not ext else ''
            if not l:continue
        out.append((l,tuple(st)))
    return out,mac,prag
def textdiff(a):
    try:h,n=expand(a,[A[1],TREE]),expand(a,[A[2],A[1],TREE])
    except LookupError as e:return [str(e)]
    if not find(A[2],a):return ['no %s.cpp in the kit'%a]
    (h,mh,ph),(n,mn,pn)=body(h),body(n)
    if h!=n:
        from difflib import SequenceMatcher
        i=next((i for i,(x,y) in enumerate(zip(h,n)) if x!=y),min(len(h),len(n)));x,y=(h[i:i+1] or [('end of file',())])[0],(n[i:i+1] or [('end of file',())])[0]
        k=sum(max(q[2]-q[1],q[4]-q[3]) for q in SequenceMatcher(None,h,n,False).get_opcodes() if q[0]!='equal')
        return ['%d lines differ, first: "%s"%s -> "%s"%s'%((k,cut(x[0]),' under %s'%(x[1],) if x[0]==y[0] else '',cut(y[0]),' under %s'%(y[1],) if x[0]==y[0] else ''))]
    if ph!=pn:return ['#pragma that acts on more than code generation: %s -> %s'%(ph,pn)]
    for k in sorted(set(mh)|set(mn)):
        if mh.get(k)!=mn.get(k):
            u=next((l for l,c in n if re.search(r'\b%s\b'%k,l+' '+repr(c))),None)
            if u:return ['switch %s changes and the row\'s own text uses it: "%s"'%(k,cut(u))]
    return []
FE=collections.defaultdict(list)
for q in table(A[5]):
    if len(q)>3 and re.fullmatch('[0-9a-f]{8}',q[0]):FE[q[0]].append(q[1:4])
def flagdiff(a):
    L=[];z=lambda s:tuple(f for f in s.split() if f not in mech.DROP and f!='-');c=mech.c.get(a)
    if c is None:return ['row not in the catalog of %s'%TREE]
    for f,o,n in FE.get(a,[]):
        if f=='CompilerFlags' and (z(n)!=z(c.get('CompilerFlags','')) or z(n)!=z(o)):L.append('CompilerFlags "%s" -> "%s"'%(c.get('CompilerFlags','') if z(o)==z(c.get('CompilerFlags','')) else o,n))
        elif f.startswith('Compiler') and f!='CompilerFlags' and n!=o:L.append('%s "%s" -> "%s"'%(f,o,n))
    return L
leaf=lambda d,a:(lambda p:(re.search(r'^// Leaf:\s*(\S+)',open(p,errors='surrogateescape').read(),re.M) or [0,None])[1] if p else None)(next((q for q in (find(x,a) for x in d) if q),None))
def objp(d,a):return next((p for p in (d+'/%s%s.obj'%(a,x) for x in ('','.new','.head')) if os.path.exists(p) and os.path.getsize(p)>=20),None)
# --- objects
def ownof(o,a,lf):
    N=[x for x in (lf,mech.own.get(a),mech.LH.get(a)) if x]
    return next(((k,v,n) for k in o.sec for v,n,ty,cl in o.defs[k] if o.sec[k][0].startswith('.text') and cl in(2,3) and any(mk(n)==mk(x) or n=='_'+x for x in N)),None)
_ok={}
def kitleaf(n):
    """address of a row of this kit whose own function has the name n and Fable.exe's bytes"""
    r=set()
    for a in LEAFOF.get(n,()):
        if a not in _ok:p=objp(A[4],a);e=p and mech.ev((a,p,n));_ok[a]=bool(e and e[0] and e[0][0])
        if _ok[a]:r.add(a)
    return r
def renamed(h,n):
    """None: the objects differ in more than names; else {old: new}"""
    f=lambda z:[q for q in z.raw[3] if not q[0].startswith(b'.debug')]
    if len(h.raw[3])!=len(n.raw[3]):return None
    P={}
    def add(x,y):
        if LAB.match(x) and LAB.match(y) or x==y:return P.setdefault(x,y)==y or bool(LAB.match(x))
        return P.setdefault(x,y)==y
    for k in h.sec:
        a,b=h.sec[k],n.sec[k]
        if a[0]!=b[0]:return None
        if a[0].startswith('.debug') or a[0]=='.sxdata':continue
        if a[2]!=b[2] or [r[:2] for r in a[3]]!=[r[:2] for r in b[3]]:return None
        for r,q in zip(a[3],b[3]):
            if not add(h.sym[r[2]][0],n.sym[q[2]][0]):return None
        x,y=sorted(h.defs[k],key=lambda d:(d[0],d[2:],P.get(d[1],d[1]))),sorted(n.defs[k],key=lambda d:(d[0],d[2:],d[1]))
        if len(x)!=len(y):return None
        if len({d[:1]+d[2:] for d in x})==len(x):
            for d,e in zip(x,y):
                if not add(d[1],e[1]):return None
    P={x:y for x,y in P.items() if x!=y and not LAB.match(x)}
    def nf(o,m):
        H,Q,C=NO['norm'](o.raw,m);return H[:2],[q for q in Q if not q[0].startswith(b'.debug')],collections.Counter({k:v for k,v in C.items() if not k[0].startswith('.debug')})
    return P if nf(h,P)==nf(n,{}) else None
def row(a):
    ph,pn=objp(A[3],a),objp(A[4],a)
    if not ph or not pn:return 'TEST_NEEDED',['no object: %s'%('HEAD' if not ph else 'kit')]
    h,n=Obj(ph),Obj(pn);lh,ln=leaf([A[1],TREE],a),leaf([A[2]],a) or leaf([A[1],TREE],a)
    oh,on=ownof(h,a,lh),ownof(n,a,ln)
    if not oh or not on:return 'TEST_NEEDED',['1: own function not found in the object of %s (Leaf line %s)'%(('HEAD',lh) if not oh else ('the kit',ln))]
    I=int(a,16);extra=lambda x:HAND.get((a,x),set())|kitleaf(x);Hn=n.slots()
    seen=set();fo=at(n,on[0],I-on[1],(on[2],a),Hn,seen,extra)
    # names only?
    P=renamed(h,n)
    if P is not None:
        ha=lambda x:homes(x)|({a} if x==oh[2] else set())
        na=lambda y:homes(y)|({a} if y==on[2] else set())|extra(y)
        pre=re.compile(r'(__ehhandler\$|__unwindfunclet\$|__ehfuncinfo\$|\?\?__[EF])(.*)$');bad=[]
        def same(x,y):
            if mk(x)==mk(y) or ha(x)&na(y):return True
            u,v=pre.match(x),pre.match(y);return bool(u and v and u[1]==v[1] and same(u[2],v[2]))
        def body(x,y):
            """the old name's own body in this object got the new name: same section, and it equals the old name's home in Fable.exe (bytes and targets)"""
            for k in h.sec:
                if k in n.sec and any(d[1]==x and d[3]==2 for d in h.defs[k]) and h.isfn(k):
                    d=[d for d in n.defs[k] if d[1]==y]
                    return next((q for q in sorted(ha(x)) if d and not at(n,k,int(q,16)-d[0][0],None,Hn,set(),na)),None)
        note=[]
        for x,y in P.items():
            z=not same(x,y) and not na(y) and body(x,y)
            idle=lambda o,q:o.isdef(q) and not any(o.sym[e[2]][0]==q or q[:4]=='??_G' and o.sym[e[2]][0]=='??_E'+q[4:] for k,d in o.sec.items() if not d[0].startswith('.debug') for e in d[3])
            if not na(y) and not ha(x) and idle(h,x) and idle(n,y):note.append('unused copy, no home for either name, nothing refers to it: %s -> %s'%(cut(x),cut(y)))
            elif z:note.append('%s has no home in the tables, but its body is the one of %s and equals %s'%(cut(y),cut(x),z))
            elif not same(x,y):bad.append('name change %s -> %s: %s'%(cut(x),cut(y),'homes %s and %s'%('/'.join(sorted(ha(x))[:2]),'/'.join(sorted(na(y))[:2])) if ha(x) and na(y) else 'no home known for '+cut(y if not na(y) else x)))
        v5,w5=retail(a)                               # equality with HEAD's object is no proof: the own function against Fable.exe
        if v5=='NAME_UNKNOWN':note+=['Fable.exe comparison: '+x for x in w5]
        elif v5!='EQUAL':bad+=['Fable.exe comparison: %s %s'%(v5,x) for x in w5]
        return ('TEST_NEEDED',['1: '+b for b in bad]) if bad else ('NAME_ONLY',['%d names changed'%len(P) if P else 'no difference']+note)
    L=[]
    # point 1
    eh,en=mech.ev((a,ph,lh)),mech.ev((a,pn,ln))
    for w,e in (('HEAD',eh),('the kit',en)):
        if not e or not e[0] or not e[0][0]:L.append('1: own function in the object of %s has not Fable.exe\'s bytes (mech.ev)'%w)
    sh=h.sec[oh[0]];sn=n.sec[on[0]];rh={r:(ty,j) for r,ty,j in sh[3]};rn={r:(ty,j) for r,ty,j in sn[3]}
    if sh[2]!=sn[2] and not L:L.append('1: fields of the own function differ from HEAD\'s')
    if {k:v[0] for k,v in rh.items()}!={k:v[0] for k,v in rn.items()}:L.append('1: relocation places of the own function differ, first at %x'%min(k for k in set(rh)|set(rn) if rh.get(k,(0,))[0]!=rn.get(k,(0,))[0]))
    else:
        fh=at(h,oh[0],I-oh[1],(oh[2],a),h.slots(),set())
        kept={r-on[1] for r in rn if h.tgt(rh[r][1])==n.tgt(rn[r][1])}
        nl=lambda f:re.sub(r'\$([A-Z]+)\d+',r'$\1',f);f0={nl(f) for f in fh}
        for f in fo:                                  # a name without a home that HEAD has at the same place is the same target (as in owncheck.py)
            if not(' has no home, Fable.exe goes to ' in f and nl(f) in f0):L.append('1: '+f)
        for f in fh:
            if 'has home' in f:L.append('1: at HEAD: '+f)
        for r in rn:
            x,y=h.sym[rh[r][1]][0],n.sym[rn[r][1]][0]
            if r-on[1] in kept:continue
            if h.tgt(rh[r][1])[0]=='in' and n.tgt(rn[r][1])[0]=='in':continue      # local data: compared at its place above
            if not (homes(x)&(homes(y)|extra(y))):L.append('1: target at %x: %s -> %s, not proven to be one address'%(r-on[1],cut(x),cut(y)))
    # points 2, 3
    L+=['2: '+x for x in textdiff(a)]+['3: '+x for x in flagdiff(a)]
    if A[5]=='-':L.append('3: NO TABLE GIVEN, flags not compared')
    # point 4
    strong=lambda o,k:o.sec[k][4] in(0,1);ch=[];gone=[k for u,k in h.unit.items() if u not in n.unit];done=set(seen);notes=[]
    for u,k in n.unit.items():
        q=h.unit.get(u)
        if q is None or h.form(q)!=n.form(k):ch.append(k)
    host={}
    for k in ch:host[k]=n.sec[k][5] if n.sec[k][4]==5 else k
    nc=0
    for p in sorted(set(host.values())):
        if p==on[0]:continue                       # own function with its EH tables: compared under point 1
        q=h.unit.get(n.key.get(p));w=cut(' '.join(n.key.get(p,('?',))[1:]))
        if n.sec[p][0]=='.drectve':L.append('4: linker directives (.drectve) differ');continue
        if not n.isfn(p):continue                  # data: below, it must have been reached
        nc+=1
        if strong(n,p):
            if q is None or not strong(h,q):L.append('4: new strong symbol %s'%w)
            else:L.append('4: strong function %s changed, it is no copy'%w)
            continue
        if len([1 for d in n.defs[p] if d[3]==2])!=1:L.append('4: %s: more than one function in the section'%w);continue
        v,nm=next((d[0],d[1]) for d in n.defs[p] if d[3]==2);g=homes(nm)|Hn.get(nm,set())
        if not g:L.append('4: copy %s%s has no home'%(cut(nm),' (new)' if q is None else ''));continue
        best=None
        for x in sorted(g):
            s=set();f=at(n,p,int(x,16)-v,None,Hn,s,lambda y:set())
            if best is None or len(f)<len(best[0]):best=(f,s,x)
        done|=best[1]
        L+=['4: copy (home %s) %s'%(best[2],f) for f in best[0]]
    got={k for k,_ in done}
    for k in ch:
        if n.isfn(k) or n.sec[k][0]=='.drectve' or k in got:continue
        w=n.key[k];u=[(d[0],d[1]) for d in n.defs[k] if homes(d[1])]
        if strong(n,k) and n.sec[k][4]!=5 and (h.unit.get(w) is None or n.sec[k][4]==0):L.append('4: new or changed data %s'%cut(' '.join(w)));continue
        if not u:
            if n.sec[host[k]][4]==5 or not n.isfn(host[k]):L.append('4: data %s differ from HEAD and cannot be compared'%cut(' '.join(w)))
            elif not any(x[0]=='4' for x in L):L.append('4: %s is not reached from its function, not compared'%cut(' '.join(w)))
            continue
        F=[at(n,k,int(x,16)-u[0][0],None,Hn,set(),lambda y:set()) for x in sorted(homes(u[0][1]))];L+=['4: data '+f for f in min(F,key=len)]
    for k in gone:
        if strong(h,k):L.append('4: strong symbol of HEAD gone: %s'%cut(' '.join(h.key[k])))
    for u,k in n.unit.items():
        q=h.unit.get(u)
        if q and h.sec[q][4]!=n.sec[k][4]:notes.append('selection %d -> %d of %s'%(h.sec[q][4],n.sec[k][4],cut(u[-1])))
    com=lambda o:{(mk(s[0]),s[1],s[4]) for s in o.sym.values() if s[2]==0 and s[4]==2 and s[1]};wk=lambda o:{(mk(s[0]),mk(o.sym[struct.unpack_from('<I',s[5],0)[0]][0])) for s in o.sym.values() if s[4]==105}
    for x in com(n)-com(h):L.append('4: new common symbol %s'%cut(x[0]))
    for x,y in wk(n)-wk(h):
        if x[:4]!='??_E' or y!='??_G'+x[4:]:L.append('4: new weak symbol %s = %s'%(cut(x),cut(y)))
    # the proven readers have to say the same
    if eh and en:
        for x in sorted((en[1]|en[2])-(eh[1]|eh[2])):L.append('4: mech.ev: copy %s differs from its home %s'%(cut(x[1]),x[0]))
        for x in sorted(en[3]-eh[3]):L.append('4: mech.ev: new strong function %s'%cut(x)) if mk(on[2])!=x else 0
        u0={mk(x) for x in OC['used'](ph)}
        for x in OC['used'](pn):
            if mk(x) not in u0 and x!=on[2]:L.append('4: owncheck: used copy without a home %s'%cut(x))
        c0={(mk(c[0]),mk(c[3])) for c in OC['copies'](ph)}
        for c in OC['copies'](pn):
            if (mk(c[0]),mk(c[3])) not in c0 and c[0]!=on[2]:L.append('4: owncheck: copy %s at %x calls %s (%s), Fable.exe goes to %s'%(cut(c[0]),c[2],cut(c[3]),c[5],c[4]))
    if L:return 'TEST_NEEDED',list(dict.fromkeys(L))
    return 'COPIES_ONLY',['own function and %d changed copies equal Fable.exe, %d copies gone; flags: as in the catalog'%(nc,sum(h.isfn(k) for k in gone))]+notes
R=[l.split()[0] for l in open(A[0]) if l.strip() and l[0]!='#'] if os.path.exists(A[0]) else A[0].split(',')
R=[r.lower().replace('0x','')[:8] for r in R];R=list(dict.fromkeys(r for r in R if re.fullmatch('[0-9a-f]{8}',r)))
if not R:sys.exit('no rows')
for i in (5,6):
    if A[i]!='-' and not os.path.exists(A[i]):sys.exit('no such table: '+A[i])
LEAFOF=collections.defaultdict(set)
for r in R:
    x=leaf([A[2]],r)
    if x:LEAFOF[x].add(r)
UNW={}
for q in table(TREE+'/rebuild/oracles/self_symbols.tsv'):
    if len(q)>3 and q[3].startswith('Unwind@'):UNW[q[0]]=q[1]
if SELFF:                                          # --self: the Unwind@ marks that the kit itself brings (its SELF_SYMBOLS.tsv or SELF_ADD.tsv); a mark only says HOW the row is compared
    for q in table(SELFF):
        if len(q)>3 and q[3]=='Unwind@'+q[0]:UNW[q[0]]=q[1]
for q in table(HANDF):
    if len(q)>3 and q[0] in UNW and q[1]==UNW[q[0]]:UNW[q[0]]=q[2]
def retail(a):
    """own function of the kit's object against Fable.exe alone (HEAD's object is not read): all bytes, every target, EH tables, strings. A target without a known address is a fault to be read"""
    p=objp(A[4],a)
    if not p:return 'NO_OBJECT',['']
    n=Obj(p);ln=leaf([A[2]],a) or leaf([A[1],TREE],a);on=ownof(n,a,ln)
    if a in UNW:                                    # unwind funclet: the function it belongs to is laid at its home; its EH tables lead to the block that must cover this address
        h=[int(x,16) for x in sorted(homes(UNW[a]))]+[int(x,16) for x in re.findall(r'parent @ 0x([0-9A-Fa-f]{8})',open(find(A[2],a) or find(TREE,a),errors='replace').read())]
        k=next(((k,d[0]) for k in n.sec for d in n.defs[k] if n.isfn(k) and d[1]==UNW[a]),None) or ownof(n,a,UNW[a]);best=None
        for x in [y for y in dict.fromkeys(h) if hx(y) not in UNW] if k else ():
            seen=set();f=at(n,k[0],x-k[1],(UNW[a],hx(x)),n.slots(),seen,lambda y:HAND.get((a,y),set()))
            c=[(q,b) for q,b in seen if b<=int(a,16)<b+len(n.sec[q][2])]
            if c and (best is None or len(f)<len(best[0])):best=(f,sum(len(n.sec[q][2]) for q,_ in c),hx(x))
        if not best:return 'NOT_FOUND',['no funclet block of %s covers this address; tried %s, reached %s'%(UNW[a],[hx(x) for x in h],[(n.sec[q][0],hx(b)) for q,b in seen] if k and h else k)]
        g=(homes(UNW[a])|HAND.get((a,UNW[a]),set())|LEAFOF.get(UNW[a],set()))-{a}      # 29 Dec: the bytes are found from the parent's address; the parent's NAME has to belong to that address
        if g and best[2] not in g:best=(best[0]+['parent %s has home %s, the block is reached from %s'%(cut(UNW[a]),'/'.join(sorted(g)[:2]),best[2])],)+best[1:]
        hd=[x for x in best[0] if ' has no home, Fable.exe goes to ' not in x]
        return ('DIFFERS' if hd else 'NAME_UNKNOWN' if best[0] else 'EQUAL'),best[0] or ['unwind block of %s, %d bytes, reached from its function at %s'%(cut(UNW[a]),best[1],best[2])]
    if not on:return 'NOT_FOUND',['own function not found (Leaf %s)'%ln]
    seen=set();f=at(n,on[0],int(a,16)-on[1],(on[2],a),n.slots(),seen,lambda x:HAND.get((a,x),set())|kitleaf(x))
    hd=[x for x in f if ' has no home, Fable.exe goes to ' not in x];sz=sum(len(n.sec[k][2]) for k,_ in seen)
    return ('DIFFERS' if hd else 'NAME_UNKNOWN' if f else 'EQUAL'),f or ['%d bytes in %d sections, all targets proven'%(sz,len(seen))]
if RETAIL:
    C=collections.Counter()
    for r in R:
        try:v,w=retail(r)
        except Exception as e:v,w='NOT_COMPARED',['%s %s'%(type(e).__name__,e)]
        C[v]+=1;print(r,v,' || '.join(w).replace('\t',' '),sep='\t',flush=True)
    print('RETAIL rows %d'%len(R),dict(C),file=sys.stderr);sys.exit(0 if C['EQUAL']==len(R) else 1)
T5={}
for q in (l.split() for l in open(A[6])) if A[6]!='-' else []:
    if len(q)>1 and T5.get(q[0],'PASS')=='PASS':T5[q[0]]=q[1]       # of several lines one that is not PASS wins
C=collections.Counter()
for r in R:
    try:v,w=row(r)
    except Exception as e:v,w='TEST_NEEDED',['not compared: %s %s'%(type(e).__name__,e)]
    if not ALL and v=='TEST_NEEDED':
        g=collections.OrderedDict()
        for x in w:g.setdefault(x[:2],[]).append(x)
        w=[y[0]+(' (+%d more)'%(len(y)-1) if len(y)>1 else '') for y in g.values()]
    C[v]+=1;print(r,v,{'PASS':'pass'}.get(T5.get(r),T5.get(r,'not run')),' || '.join(w).replace('\t',' '),sep='\t',flush=True)
print('COPIESONLY rows %d'%len(R),dict(C),file=sys.stderr)
