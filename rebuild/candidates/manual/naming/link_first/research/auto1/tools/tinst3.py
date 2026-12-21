"""tinst.py: template-instance harvest generator (FZ2 pilot). For a target T whose binder B emits a pick-any copy of spelling X that is
byte-identical to retail at T: new T source = B's declarations (directives, forward decls, type definitions; no function bodies) + one explicit
instantiation of X. Compile with T's catalog flags, grade X against retail, compare with B's copy (bytes + relocation names)."""
import sys,os,re,json,pickle,subprocess,collections,hashlib,glob
S0='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'
HERE=S0+'/fz2/tools'; sys.path.insert(0,HERE)
import coff
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'
ROOT=os.environ.get('AUTO1_ROOT',S+'/wt_gen4')
sys.path.insert(0,ROOT+'/tools/decomp_pipeline'); sys.dont_write_bytecode=True
import verify_and_land as V
_ix=pickle.load(open(os.environ.get('AUTO1_IDX',S+'/auto1/work/idx70b.pkl'),'rb')); ent,rec,rev=_ix[0],_ix[1],_ix[2]
exe=coff.Exe(S+'/dl/game/Fable The Lost Chapters/Fable.exe')
BASE=["/O2","/Oy","/W3"]
PAR={}
for l in open(S+'/fz2/probe/rows.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[1]=='thin': PAR[q[0]]=q[4].split(',')[0]
def flags_of(a):
    kv=ent[a]; fl=kv.get("CompilerFlags","").split(); extra=[f for f in fl if f not in BASE] if fl else []
    if fl and any(re.match(r"/O[12sxtdgib]",f) for f in fl) and "/Oy" not in fl and "/Oy-" not in extra: extra.append("/Oy-")
    flags=BASE+extra; return kv.get("Compiler",""), flags+V.row_defines(flags)
def undname(sym):
    out=subprocess.run(['llvm-undname',sym],capture_output=True,text=True).stdout.strip().split('\n')
    return out[1] if len(out)>1 and 'error' not in out[1] else None
def split_top(s):
    out,dep,cur=[],0,''
    for ch in s:
        if ch in '<(': dep+=1
        elif ch in '>)': dep-=1
        if ch==',' and dep==0: out.append(cur.strip()); cur=''
        else: cur+=ch
    if cur.strip(): out.append(cur.strip())
    return out
def cty(t):
    t=re.sub(r'\b(class|struct|union|enum) ','',t)
    while '>>' in t: t=t.replace('>>','> >')
    return t.strip()
def inst_line(sym):
    d=undname(sym)
    if not d: return None,'undname'
    m=re.match(r'^(?:(public|protected|private): )?(?:(virtual|static) )?(.*?)\b(__thiscall|__fastcall|__cdecl|__stdcall) (.*)$',d)
    if not m: return None,'parse'
    acc,sto,ret,cc,rest=m.groups(); dep=0; cut=None
    for i,ch in enumerate(rest):
        if ch=='<': dep+=1
        elif ch=='>': dep-=1
        elif ch=='(' and dep==0: cut=i; break
    if cut is None: return None,'parse2'
    mt=re.match(r'^\((.*)\)( const)?$',rest[cut:])
    if not mt: return None,'parse3'
    name=rest[:cut]; params='' if mt.group(1) in ('void','') else ', '.join(cty(p) for p in split_top(mt.group(1)))
    ccs='' if cc=='__thiscall' else cc+' '
    return 'template %s %s%s(%s)%s;'%(cty(ret),ccs,cty(name),params,mt.group(2) or ''),None
def strip_comments(t):
    def rep(m):
        s=m.group(0)
        return ' ' if s.startswith('/') else s
    return re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'',rep,t,flags=re.S)
def decls_only(text):
    """top-level chunks: keep directives and anything ending in ';' (declarations / type definitions); drop function bodies; recurse namespaces"""
    t=strip_comments(text); out=[]; i=0; n=len(t)
    def chunk(t,i,n):
        res=[]
        while i<n:
            # skip ws
            while i<n and t[i] in ' \t\r\n': i+=1
            if i>=n: break
            if t[i]=='#':
                j=i
                while True:
                    k=t.find('\n',j)
                    if k<0: k=n; break
                    if t[k-1]=='\\' : j=k+1; continue
                    break
                res.append(t[i:k]); i=k+1; continue
            if t[i]=='}': return res,i+1
            # read to ';' at depth 0 or matching '}' of a body
            j=i; dep=0; body=False
            while j<n:
                ch=t[j]
                if ch=='{':
                    if dep==0:
                        head=t[i:j]
                        if re.match(r'\s*(namespace\b[^;{(]*|extern\s+"C"\s*)$',' '+head.replace('"C"','"C"')) or re.match(r'^\s*namespace\b[^;{(]*$',head) or re.match(r'^\s*extern\s*"C"\s*$',text_at(text,t,i,j)):
                            inner,j2=chunk(t,j+1,n)
                            if inner: res.append(head+'{\n'+'\n'.join(inner)+'\n}')
                            i=j2; j=None; break
                    dep+=1
                elif ch=='}':
                    dep-=1
                    if dep==0:
                        # body closed: function definition unless followed by ';' or declarator
                        k=j+1
                        while k<n and t[k] in ' \t\r\n': k+=1
                        head=t[i:t.find('{',i)]
                        is_type=re.match(r'^\s*(template\s*<.*>\s*)?(typedef\s+)?(struct|class|union|enum)\b',head,re.S) and '(' not in re.sub(r'<[^<>]*>','',re.sub(r'__declspec\([^)]*\)','',head)).split(':')[0]
                        if is_type:
                            e=t.find(';',j)
                            res.append(t[i:e+1]); i=e+1; j=None; break
                        if k<n and t[k]==';' and '=' in head:   # initializer
                            res.append(t[i:k+1]); i=k+1; j=None; break
                        if os.environ.get('AUTO1_DROP_SPEC') and re.match(r'^\s*template\s*<\s*>',head):
                            res.append(head.rstrip()+';')   # AUTO1: an explicit specialization is a strong definition: keep its declaration only
                        elif not os.environ.get('TINST_PURE') and (re.match(r'^\s*template\s*<',head) or re.search(r'\b(inline|__inline|__forceinline)\b',head)):
                            res.append(t[i:j+1])   # template / inline definition: emits nothing unless used
                        i=j+1; j=None; break   # function body dropped
                elif ch==';' and dep==0:
                    s=t[i:j+1]
                    if not re.match(r'^\s*template\s+[^<\s]',s): res.append(s)
                    i=j+1; j=None; break
                j+=1
            if j is not None: break
        return res,n
    def text_at(text,t,i,j): return t[i:j]
    res,_=chunk(t,0,n)
    return '\n'.join(res)+'\n'
def build(T,B,X,work):
    import glob as _g
    _bp=_g.glob(ROOT+'/rebuild/src/compiled/*/*/*_%s.cpp'%PAR.get(B,B))
    if not _bp: return dict(status='NOBINDER')
    srcB=open(_bp[0],errors='replace').read()
    line,err=inst_line(X)
    if not line: return dict(status='NOLINE',why=err)
    dec=decls_only(srcB)
    if os.environ.get('TINST_PRAGMA')=='head':
        # LF22: the row keeps its HEAD optimize pragma (EXTRA_RULES 2026-12-20 ruling A, alignment): drop the binder's optimize pragmas, add
        # #pragma optimize("s", on) after the declarations when the HEAD self source carries one
        dec='\n'.join(l for l in dec.split('\n') if not re.match(r'\s*#\s*pragma\s+optimize',l))+'\n'
        import glob as _g; _h=_g.glob(ROOT+'/rebuild/src/compiled/*/*/*_%s.cpp'%T); hsrc=open(_h[0],errors='replace').read() if _h else ''
        if re.search(r'#\s*pragma\s+optimize\s*\(\s*"s"',hsrc): dec+='#pragma optimize("s", on)\n'
    if os.environ.get('TINST_R4B'):
        # LF22 (main ruling 2026-12-21): declaration-only R4b lines for debt helpers the leaf calls (stock R4b check in the kit build)
        for l_ in open(os.environ['TINST_R4B']):
            q_=l_.rstrip('\n').split('\t')
            if q_[0]==T:
                hl,_e=inst_line(q_[1])
                if hl: dec+='template<> '+hl[len('template '):]+'\n'
    src=dec+line+'\n'
    want,flags=flags_of(T)
    V.use_toolset(want); e=V.toolset_env(V.env())
    os.makedirs(work,exist_ok=True)
    sp=f'{work}/{T}.cpp'; open(sp,'w').write(V.vc71(src)); ob=f'{work}/{T}.obj'
    if os.path.exists(ob): os.unlink(ob)
    r=subprocess.run(([V.WINE] if V.WINE else [])+[str(V.CL_EXE)]+V.tool_args(['/nologo','/c']+flags+['/Fo'+ob,sp]),capture_output=True,text=True,errors='replace',env=e,timeout=120)
    V.use_toolset('')
    if r.returncode or not os.path.exists(ob):
        errs=[l for l in (r.stdout+r.stderr).splitlines() if 'error' in l]
        return dict(status='SRC_FAIL',why=' | '.join(x.split(': ',1)[-1][:140] for x in errs[:2]),line=line)
    o=coff.Obj(ob); f=o.func(X)
    if not f: return dict(status='NOT_EMITTED',line=line,defs=len(o.defs))
    sel,raw,rels=f
    selfobj=coff.Obj(S+'/fz2/probe/obj/'+T+'.obj') if os.path.exists(S+'/fz2/probe/obj/'+T+'.obj') else None
    n=len(raw); ret=exe.read(int(T,16),n)
    sf=selfobj.func(rec[T]['self']) if selfobj else None
    sizeok = (sf is None) or len(sf[1])==n
    grade='MATCH' if raw==ret and sizeok else ('RELOCATION_MATCH' if coff.mask(raw,rels)==coff.mask(ret,rels) and sizeok else 'DIFFER')
    bob=S+'/fz2/probe/obj/'+PAR.get(B,B)+'.obj'
    if not os.path.exists(bob) or os.environ.get('TINST_BINDER_FRESH'):
        # LF22: compile the binder row at the tree (its own catalog flags) when the FZ2 probe has no object for it
        bob=f'{work}/{PAR.get(B,B)}.bind.obj'
        if not os.path.exists(bob):
            bw,bfl=flags_of(PAR.get(B,B)); V.use_toolset(bw); be=V.toolset_env(V.env())
            bsp=f'{work}/{PAR.get(B,B)}.bind.cpp'; open(bsp,'w').write(V.vc71(srcB))
            subprocess.run(([V.WINE] if V.WINE else [])+[str(V.CL_EXE)]+V.tool_args(['/nologo','/c']+bfl+['/Fo'+bob,bsp]),capture_output=True,text=True,errors='replace',env=be,timeout=300)
            V.use_toolset('')
        if not os.path.exists(bob): return dict(status='BINDER_FAIL',line=line)
    bo=coff.Obj(bob); bf=bo.func(X)
    ident = bf is not None and bf[0]==sel and bf[1]==raw and bf[2]==rels
    # other shared COMDATs between new object and B
    shared=[s for s in o.defs if s in bo.defs and s!=X and o.func(s) and o.func(s)[0]==2]
    sh_ok=sum(1 for s in shared if o.func(s)==bo.func(s))
    extra=[s for s in o.defs if s not in bo.defs]
    strong=[s for s in o.defs if o.func(s) and o.func(s)[0] in (0,1) and (o.defs[s][2]>>4)==2]
    return dict(status=grade,sel=sel,ident_B=ident,shared=len(shared),shared_ok=sh_ok,extra=len(extra),strong=len(strong),line=line,flagsdiff=(flags_of(T)!=flags_of(B)))
# ---- AUTO1 additions (2026-12-21) ----------------------------------------------------------------------------------------------
# PAR (thin rows -> parent) recomputed at ROOT; binder and HEAD self compiled fresh at ROOT; inline-helper emit form for members of
# non-template classes (C2945 rows): the confirmed rule-3 shape "inline + scaffolding helper" (0x0041C780 / 0x0042D910 form): an
# anonymous-namespace helper under #pragma inline_depth(0) that calls the member qualified (no virtual dispatch), so the object emits
# the header inline body as a pick-any COMDAT. The helper is internal (hashed ?A0x name), never called, removed by /OPT:REF.
INC=re.compile(r'#\s*include\s*"([^"]*src/compiled/[^"]*\.cpp)"')
_bysrc={kv["Source"].split('/')[-1]:a for a,kv in ent.items()}
PAR={}
def rowpath(a):
    kv=ent.get(a); return ROOT+'/rebuild/src/compiled/'+kv['Source'] if kv else None
def thin_parent(a):
    p=rowpath(a)
    try: s0=open(p,encoding='utf-8',errors='replace').read()
    except Exception: return None
    incs=INC.findall(s0)
    body=[l for l in s0.splitlines() if l.strip() and not l.strip().startswith('//') and not INC.search(l)]
    if incs and not body: return _bysrc.get(incs[0].split('/')[-1])
    return None
def par(a):
    if a not in PAR: PAR[a]=thin_parent(a) or a
    return PAR[a]
def compile_src(src,flags_owner,work,name):
    want,flags=flags_of(flags_owner); V.use_toolset(want); e=V.toolset_env(V.env())
    sp=f'{work}/{name}.cpp'; open(sp,'w').write(V.vc71(src)); ob=f'{work}/{name}.obj'
    if os.path.exists(ob): os.unlink(ob)
    try:
        r=subprocess.run(([V.WINE] if V.WINE else [])+[str(V.CL_EXE)]+V.tool_args(['/nologo','/c']+flags+['/Fo'+ob,sp]),capture_output=True,text=True,errors='replace',env=e,timeout=150,stdin=subprocess.DEVNULL)
        out=r.stdout+r.stderr; rc=r.returncode
    except subprocess.TimeoutExpired: out='TIMEOUT'; rc=99
    V.use_toolset('')
    return (ob if rc==0 and os.path.exists(ob) else None), out
def obj_of_row(a,work):
    p=par(a); ob=f'{work}/{p}.head.obj'
    if os.path.exists(ob): return ob
    try: src=open(rowpath(p),encoding='utf-8',errors='replace').read()
    except Exception: return None
    o,_=compile_src(src,p,work,p+'.head'); return o
def parse_und(sym):
    """-> dict(acc, static, virtual, ret, cc, scope, name, params[list], const) from llvm-undname, or None"""
    d=undname(sym)
    if not d: return None
    m=re.match(r'^(?:(public|protected|private): )?(?:(virtual|static) )?(.*?)\b(__thiscall|__fastcall|__cdecl|__stdcall) (.*)$',d)
    if not m:
        m2=re.match(r'^(?:(public|protected|private): )?(__thiscall|__fastcall|__cdecl|__stdcall) (.*)$',d)   # ctor / dtor
        if not m2: return None
        acc,cc,rest=m2.groups(); sto=None; ret=''
    else: acc,sto,ret,cc,rest=m.groups()
    dep=0; cut=None
    for i,ch in enumerate(rest):
        if ch=='<': dep+=1
        elif ch=='>': dep-=1
        elif ch=='(' and dep==0: cut=i; break
    if cut is None: return None
    mt=re.match(r'^\((.*)\)( const)?$',rest[cut:])
    if not mt: return None
    full=rest[:cut]; dep=0; k=None
    for i in range(len(full)-1,-1,-1):
        ch=full[i]
        if ch=='>': dep+=1
        elif ch=='<': dep-=1
        elif ch==':' and dep==0 and i>0 and full[i-1]==':': k=i-1; break
    if k is None: return dict(acc=acc,static=sto=='static',virtual=sto=='virtual',ret=cty(ret),cc=cc,scope='',name=cty(full),params=[] if mt.group(1) in ('void','') else [cty(p) for p in split_top(mt.group(1))],const=bool(mt.group(2)))
    return dict(acc=acc,static=sto=='static',virtual=sto=='virtual',ret=cty(ret),cc=cc,scope=cty(full[:k]),name=full[k+2:].strip(),
                params=[] if mt.group(1) in ('void','') else [cty(p) for p in split_top(mt.group(1))],const=bool(mt.group(2)))
def decl_param(t,n):
    """declare a parameter of type t named n (function pointer / array types: the name goes inside)"""
    m=re.match(r'^(.*\(\s*__\w+\s*\*|.*\(\s*\*)(\s*\).*)$',t)
    if m: return m.group(1)+' '+n+m.group(2)
    return t+' '+n
def helper_text(sym,tag):
    u=parse_und(sym)
    if not u or not u['scope']: return None,'helper: no class scope'
    if '...' in u['params']: return None,'helper: varargs'
    C=u['scope']; nm=u['name']; base=C.split('::')[-1].split('<')[0]
    ps=[decl_param(p,'a%d'%i) for i,p in enumerate(u['params'])]; args=', '.join('a%d'%i for i in range(len(u['params'])))
    if nm==base:                                   # constructor
        if not u['params'] and False: pass
        body='new (where) %s(%s);'%(C,args); sig='void* where'+(', '+', '.join(ps) if ps else '')
        pre='#include <new>\n'
    elif nm=='~'+base:
        body='p->%s::~%s();'%(C,base); sig='%s* p'%C; pre=''
    elif u['static']:
        body='%s::%s(%s);'%(C,nm,args); sig=', '.join(ps) or 'void'; pre=''
    else:
        cq='const ' if u['const'] else ''
        body='p->%s::%s(%s);'%(C,nm,args); sig='%s%s* p'%(cq,C)+(', '+', '.join(ps) if ps else ''); pre=''
    h=('%snamespace {\n// Fidelity: scaffolding, not retail (rule 3 inline + scaffolding helper, the 0x0041C780 form): emits the header inline\n'
       '//   body of %s as a pick-any COMDAT; internal to this TU (hashed name), never called.\n'
       '#pragma inline_depth(0)\nvoid AutoEmit_%s(%s)\n{\n    %s\n}\n#pragma inline_depth()\n}\n')%(pre,nm,tag,sig,body)
    return h,None
def build3(T,B,X,work,form):
    Bp=par(B); bp=rowpath(Bp)
    if not bp or not os.path.exists(bp): return dict(status='NOBINDER')
    srcB=open(bp,errors='replace').read()
    dec=decls_only(srcB)
    dec='\n'.join(l for l in dec.split('\n') if not re.match(r'\s*#\s*pragma\s+optimize',l))+'\n'
    if os.environ.get('AUTO1_STRIP_DECLONLY'):   # U rows: the binder only declares X (a decl-only opt-in); the new self needs the body
        dec='\n'.join(l for l in dec.split('\n') if not re.match(r'\s*#\s*define\s+\w*(DECL_ONLY|_DECL\b|OUTOFLINE|OUT_OF_LINE|CALLED)\w*',l))+'\n'
    hp=rowpath(T); hsrc=open(hp,errors='replace').read() if hp and os.path.exists(hp) else ''
    if re.search(r'#\s*pragma\s+optimize\s*\(\s*"s"',hsrc): dec+='#pragma optimize("s", on)\n'
    if os.environ.get('AUTO1_FORM')=='hdr':
        # U rows (FZ1's proposed pilot): the caller only declares X; take the body from the shared STLport headers: drop the binder's
        # top-level namespace std blocks (row-local std models) and include the shared container headers before the instantiation
        dec=re.sub(r'(?m)^namespace\s+std\s*\{.*?^\}', '', dec, flags=re.S)
        dec='#include "stlport/fable_containers.h"\n#include "stlport/fable_deque.h"\n'+dec
    if form=='tmpl':
        line,err=inst_line(X)
        if not line: return dict(status='NOLINE',why=err,form=form)
    else:
        line,err=helper_text(X,T)
        if not line: return dict(status='NOLINE',why=err,form=form)
    src=dec+line+'\n'
    os.makedirs(work,exist_ok=True)
    ob,out=compile_src(src,T,work,T+'.'+form)
    if not ob:
        errs=[l for l in out.splitlines() if 'error' in l]
        return dict(status='SRC_FAIL',why=' | '.join(x.split(': ',1)[-1][:140] for x in errs[:2]) or out[-200:],line=line[:300],form=form)
    o=coff.Obj(ob); f=o.func(X)
    if not f: return dict(status='NOT_EMITTED',line=line[:300],defs=len(o.defs),form=form)
    sel,raw,rels=f
    n=len(raw); ret=exe.read(int(T,16),n)
    so=obj_of_row(T,work); selfobj=coff.Obj(so) if so else None
    sf=selfobj.func(rec[T]['self']) if (selfobj and T in rec and rec[T]['self']) else None
    sizeok=(sf is None) or len(sf[1])==n
    grade='MATCH' if raw==ret and sizeok else ('RELOCATION_MATCH' if coff.mask(raw,rels)==coff.mask(ret,rels) and sizeok else 'DIFFER')
    bob=obj_of_row(B,work)
    if not bob: return dict(status='BINDER_FAIL',line=line[:300],form=form)
    bo=coff.Obj(bob); bf=bo.func(X)
    ident=bf is not None and bf[0]==sel and bf[1]==raw and bf[2]==rels
    bdef=bf is not None
    shared=[s for s in o.defs if s in bo.defs and s!=X and o.func(s) and o.func(s)[0]==2]
    sh_ok=sum(1 for s in shared if o.func(s)==bo.func(s))
    extra=[s for s in o.defs if s not in bo.defs and '?A0x' not in s and not s.startswith('??_C@')]
    strong=[s for s in o.defs if o.func(s) and o.func(s)[0] in (0,1) and (o.defs[s][2]>>4)==2 and '?A0x' not in s]
    return dict(status=grade,sel=sel,ident_B=ident,shared=len(shared),shared_ok=sh_ok,extra=len(extra),extra_syms=extra[:6],strong=len(strong),
                strong_syms=strong[:4],binder_defines=bdef,line=line[:300],form=form,sizeok=sizeok,self_size=(len(sf[1]) if sf else None),n=n,flagsdiff=(flags_of(T)!=flags_of(B)))
if __name__=='__main__':
    rows=[l.split() for l in open(sys.argv[1]) if l.strip()]
    out=open(sys.argv[2],'a'); work=os.environ.get('AUTO1_WORK',S+'/auto1/work/tinst3')
    for T,B,X in rows:
        r=None
        for form in ('tmpl','helper'):
            try: r=build3(T,B,X,work,form)
            except Exception as ex: r=dict(status='EXC',why=repr(ex)[:200],form=form)
            if form=='tmpl' and r['status']=='SRC_FAIL' and 'C2945' in r.get('why',''): r['tmpl_why']='C2945'; continue
            if form=='tmpl' and r['status']=='NOLINE': continue
            break
        r.update(T=T,B=B,X=X); out.write(json.dumps(r)+'\n'); out.flush()
        print(T,B,r.get('form'),r['status'],r.get('ident_B'),r.get('why','')[:120],flush=True)
