"""unitgen.py OUT [LIMIT] : groups of GROUPS.tsv that one unit holds whole -> verdict for each group (VERDICT.tsv). A group is refused by itself, with the reason, when a rule fails:
 R1 every row function has one and the same original object in a PDB, no two source files,, and belongs to one class (or a class inside it)
 R2 the unit's object holds every row function equal to Fable.exe with every call target (the object is compiled at the head: see hdcc.py, FRESH)
 R3 same toolset and the same runtime library (/DEFAULTLIB of the objects: LIBC or MSVCRT); another flag that differs becomes a CATALOG_EDITS line.
    A kit never has units of both libraries: the gate links all its changed objects together (unitmake.py refuses it)
 R4 the selection (strong or pick-any) of each row function is the same in the unit and in the row's own object
 R5 the row's own object has no data of its own, no start-up function, and nothing that the unit lacks and no other object offers
 R6 no other row, and no test, includes the file that becomes thin; the row's test defines no function that the unit has (the run of the test: unitrun.py)
 R7 retail's copies stay (owner, 2 January 2027): no function that goes (any function the row's own object defines) has a name that stands at two or more addresses,
    and every row of the group has a function of its own in the unit (two rows never share one)
 R8 the unit holds no copy that differs: every function of its object that has an address is equal to Fable.exe there (a thin row would take the wrong copy over)"""
import sys,os; A=sys.argv[1:]; SRC_=open('w/J/dbltab.py').read(); exec(SRC_.split("D=collections.defaultdict(set); no=[]")[0].replace("A=sys.argv[1:]","A=sys.argv[1:] or ['x']"))
OUT=sys.argv[1] if len(sys.argv)>1 else os.environ.get('UNOUT','w/UN'); CAT=C()
for u in ROWS: OP[u]=op(u)[1]
exec("OB={}"+SRC_.split("OB={}")[1].split("def used")[0])
for a in P:
    if not LEAF.get(a):
        m=re.search(r'^// Leaf: *(\S+)',open(W+P[a],encoding='latin1').read(4000),re.M); LEAF[a]=ah(m[1]) if m else ''
O=pickle.load(open('w/J/PDBFILE.pkl','rb'))
def own_(o,a):
    l=LEAF.get(a)
    if not l: return None
    return l if l in o.fn else next((x for x in o.fn if x.startswith((l+'@','?'+l+'@'))),None)
def origin(n):   # the (object, source file) pairs of a name; a deleting destructor is looked up by its class's destructor too
    R=set()
    for q in [n]+([n.replace('??_G','??_E',1),'??1'+n[4:].split('@@')[0]+'@@'] if n.startswith('??_G') else []):
        for k in O:
            for m in ([q] if not q.startswith('??1') else [x for x in (q+'UAE@XZ',q+'QAE@XZ') if x in O[k]]):
                R|={(x[0].lower(),x[1].lower(),q==n) for x in O[k].get(m,())}
    e={x[:2] for x in R if x[2]}; return e or {x[:2] for x in R}
def scope(n):    # class path of a member function, innermost first
    m=re.match(r'\?(?:\?\$[\w]+@.*?@@|\?_[A-Z0-9]|\?[0-9A-Z]|[A-Za-z_]\w*@)(.*?)@@',n); return tuple(m[1].split('@')) if m else ()
def syms(p):     # name -> (selection or 1 for strong, kind) ; sections
    b=open(p,'rb').read(); _,ns,_,ps,nn,oh,_=struct.unpack_from('<HHIIIHH',b,0); st=ps+18*nn; sel={}; R={}; loc=[]; i=0
    nm=lambda x:(x.rstrip(b'\0') if x[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0',1)[0]).decode('latin1')
    sec=[b[20+40*k:28+40*k].rstrip(b'\0').decode('latin1') for k in range(ns)]; size=[struct.unpack_from('<I',b,20+40*k+16)[0] for k in range(ns)]
    while i<nn:
        q=ps+18*i; v,sc,ty,c,ax=struct.unpack_from('<IhHBB',b,q+8)
        if c==3 and ax and v==0 and sc>0 and sc not in sel: sel[sc]=b[q+32]
        if sc>0 and c in(2,3) and not(c==3 and ax and v==0): (R.__setitem__(nm(b[q:q+8]),(sc,c)) if c==2 else loc.append((nm(b[q:q+8]),sc)))
        i+=1+ax
    return {n:(sel.get(s,0),sec[s-1]) for n,(s,c) in R.items()},[(n,sec[s-1],sel.get(s,0)) for n,s in loc],[(x,z,sel.get(k+1,0)) for k,(x,z) in enumerate(zip(sec,size)) if z]
def crt(p): return ' '.join(sorted({x.decode().upper() for x in re.findall(rb'/DEFAULTLIB:"?(LIBC\w*|MSVCRT\w*)',open(p,'rb').read(),re.I)})) or 'none'
ADR=None
def addresses(n):      # every address at which a name stands: the tracker's table at the head, the committed one, and the rows' own names
    global ADR
    if ADR is None:
        ADR=collections.defaultdict(set)
        for f in (os.environ.get('NAMES','w/UN/NAMES_head.tsv'),W+'rebuild/candidates/manual/naming/status/NAMES.tsv'):
            for l in list(open(f,encoding='utf-8',errors='replace'))[1:]:
                x=l.rstrip('\n').split('\t')
                if len(x)>1 and x[1] and x[0]!='00000000': ADR[x[1]].add(x[0].lower())
        for a in P:
            if LEAF.get(a): ADR[LEAF[a]].add(a)
    return ADR[n]
def goes(a,strong_only=False): s=syms(OP[a])[0]; return sorted(n for n,(k,sec) in s.items() if sec.startswith('.text') and (not strong_only or k in(0,1)))
DEF=None
def definers():
    global DEF
    if DEF is None:
        DEF=collections.defaultdict(list)
        for u in ROWS:
            if OP.get(u):
                for n in syms(OP[u])[0]: DEF[n].append(u) if len(DEF[n])<4 else None
    return DEF
INC=None
def includers(a):
    global INC
    if INC is None:
        INC=collections.defaultdict(list)
        for l in subprocess.run(['grep','-rohHE','--include=*.cpp',r'#include "[^"]*_[0-9a-f]{8}\.cpp"',W+'rebuild/src',W+'rebuild/tests'],capture_output=True,text=True).stdout.splitlines():
            f,i=l.split(':',1); INC[i[-13:-5]].append(f[len(W):])
    return INC[a]
import subprocess
def judge(g):
    u=g[4]; U=g[6].split(); rows=sorted({a for x in U for a in ROWS[x]}); thin=[a for a in rows if a!=u and unit(a)!=u]; why=[]; flags=[]
    o=ob(u); su,lu,secu=syms(OP[u]); ors=[]; sc=[]
    for a in rows:
        n=LEAF.get(a) or ''; x=origin(n); ors.append(x); sc.append(scope(n))
        if not x: why.append('R1 %s has no PDB name (%s)'%(a,n[:60]))
    ob_=set.intersection(*[{y[0] for y in x} for x in ors]) if ors else set(); fk=[{y[1] for y in x if y[1]!='-'} for x in ors]; fi=set.intersection(*[x for x in fk if x]) if any(fk) else set()
    if all(ors) and not ob_: why.append('R1 not one original object: '+' ; '.join(a+' '+'/'.join(sorted({y[0] for y in x})) for a,x in zip(rows,ors)))
    if any(fk) and not fi: why.append('R1 not one original file: '+' ; '.join(a+' '+'/'.join(sorted(x)) for a,x in zip(rows,fk)))
    if not any(fk): why.append('R1 no row function has a source file in a PDB')
    f=' '.join((sorted(ob_)+['-'])[:1]+(sorted(fi)+['-'])[:1])     # a function that the compiler makes has an object in the PDB, but no file
    if not all(sc): why.append('R1 not a member function: '+' '.join(a for a,s in zip(rows,sc) if not s))
    else:
        m=min(sc,key=len)
        if not all(s[-len(m):]==m for s in sc) or m in((),('NScript',)): why.append('R1 more than one class: '+' '.join('::'.join(reversed(s)) for s in sorted(set(sc))))
        elif len(set(sc))>1 and scope(LEAF[u])!=m: why.append('R1 the unit belongs to an inner class: '+'::'.join(reversed(scope(LEAF[u]))))
    for a in rows:
        n=own_(o,a); r=compare(o,n,a) if n else ('missing','')
        if r[0]!='equal': why.append('R2 %s %s'%(a,r[0]))
    hm=collections.defaultdict(list); [hm[own_(o,a)].append(a) for a in rows if own_(o,a)]
    for n,x in hm.items():
        if len(x)>1: why.append('R7 one function of the unit for %d addresses: %s %s'%(len(x),n[:60],' '.join(x)))
    R_={own_(o,a) for a in rows}
    for n in sorted(o.fn):
        if n not in R_ and addresses(n) and not any(compare(o,n,x)[0]=='equal' for x in sorted(addresses(n))): why.append('R8 the unit has a copy that differs: %s at %s'%(n[:80],' '.join(sorted(addresses(n))[:3])))
    for a in thin:
        for n in (goes(a) if OP.get(a) else []):
            if len(addresses(n))>1: why.append('R7 %s: the name of a function that goes stands at %s: %s'%(a,' '.join(sorted(addresses(n))[:4]),n[:70]))
        if (CAT[a].get('Compiler') or '')!=(CAT[u].get('Compiler') or ''): why.append('R3 toolset of %s'%a)
        x,y=CAT[a].get('CompilerFlags'),CAT[u].get('CompilerFlags')
        if x!=y: flags.append((a,x or '-',y or '-'))
        if unit(a)!=a: why.append('R6 %s is a thin row of %s already'%(a,unit(a))); continue
        if not OP.get(a): why.append('R5 no object of '+a); continue
        if crt(OP[a])!=crt(OP[u]): why.append('R3 %s has the runtime library %s, its unit has %s'%(a,crt(OP[a]),crt(OP[u])))
        s,l,sec=syms(OP[a]); n=own_(ob(a),a); k=own_(o,a)
        if n and k and (s.get(n,(None,))[0] in(0,1))!=(su.get(k,(None,))[0] in(0,1)): why.append('R4 %s is %s in its own object, %s in the unit'%(a,s.get(n),su.get(k)))
        dt=[x for x in sec if x[0].startswith(('.data','.bss','.rdata','.CRT')) and x[2] in(0,) and x[0] not in('.rdata$r',)]; dt and why.append('R5 %s has data of its own: %s'%(a,' '.join('%s:%d'%x[:2] for x in dt)))
        st=[x for x in list(s)+[y[0] for y in l] if re.match(r'_?\$E\d|_\$E',x) or '$initializer$' in x or 'dynamic' in x]; st and why.append('R5 %s has start-up functions: %s'%(a,' '.join(st[:3])))
        lost=[x for x in s if x not in su]; gone=[x for x in lost if not [d for d in definers()[x] if d not in U]]
        gone and why.append('R5 %s is the only object with %s'%(a,' '.join(x[:70] for x in gone[:3])))
        inc=[x for x in includers(a)]; inc and why.append('R6 %s is included by %s'%(a,' '.join(x[-60:] for x in inc[:3])))
    return rows,thin,why,flags,f
if __name__=='__main__' and 'LIB' not in os.environ:
    G=[l.rstrip('\n').split('\t') for l in open('w/J/DBLGRP.tsv')][1:]; os.makedirs(OUT,exist_ok=True); out=open(OUT+'/VERDICT.tsv','w'); print('verdict','cure','unit','thin rows','file in the PDB','flag lines','reasons',sep='\t',file=out); cn=collections.Counter(); wy=collections.Counter()
    for g in G:
        if g[1]!='one unit holds all': cn['no unit holds all']+=1; print('left out',g[0],g[4],g[6],'-','-','no unit holds all (%s)'%g[5],sep='\t',file=out); continue
        if not g[0].startswith('header function: one unit with the class'): cn['other cure: '+g[0]]+=1; print('left out',g[0],g[4],g[6],'-','-','needs another cure',sep='\t',file=out); continue
        rows,thin,why,fl,f=judge(g); v='refused' if why else 'ok'; cn[v]+=1; [wy.update([w[:2]+' '+re.sub(r'00[0-9a-f]{6}','*',w[3:])[:40]]) for w in why]
        print(v,g[0],g[4],' '.join(thin),f,' '.join(x[0] for x in fl) or '-',' | '.join(why) or '-',sep='\t',file=out)
    print(dict(cn)); [print(v,k) for k,v in wy.most_common(40)]
