"""tinst.py: template-instance harvest generator (FZ2 pilot). For a target T whose binder B emits a pick-any copy of spelling X that is
byte-identical to retail at T: new T source = B's declarations (directives, forward decls, type definitions; no function bodies) + one explicit
instantiation of X. Compile with T's catalog flags, grade X against retail, compare with B's copy (bytes + relocation names)."""
import sys,os,re,json,pickle,subprocess,collections,hashlib
HERE='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/fz2/tools'; sys.path.insert(0,HERE)
import coff
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'
ROOT=S+'/fz2/tree'
sys.path.insert(0,ROOT+'/tools/decomp_pipeline'); sys.dont_write_bytecode=True
import verify_and_land as V
ent,rec,rev=pickle.load(open(S+'/fz2/work/idx.pkl','rb'))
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
                        if not os.environ.get('TINST_PURE') and (re.match(r'^\s*template\s*<',head) or re.search(r'\b(inline|__inline|__forceinline)\b',head)):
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
if __name__=='__main__':
    rows=[l.split() for l in open(sys.argv[1]) if l.strip()]
    out=open(sys.argv[2],'a')
    for T,B,X in rows:
        try: r=build(T,B,X,S+'/fz2/'+os.environ.get('TINST_WORK','tinst_work'))
        except Exception as ex: r=dict(status='EXC',why=repr(ex)[:200])
        r.update(T=T,B=B,X=X); out.write(json.dumps(r)+'\n'); out.flush()
        print(T,B,r['status'],r.get('ident_B'),r.get('why','')[:150],flush=True)
