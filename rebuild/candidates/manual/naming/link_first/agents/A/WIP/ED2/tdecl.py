"""tdecl.py ROW... : the cure 'declare the one instance': for every used differing copy of a template function, a line 'template <> RET NAME(ARGS);' behind the row's last #include. The object then emits no copy of its own and its
calls go to the landed home. Tried together, then one by one; kept when own function and class tables are unchanged, no landed copy gets worse, and no new undefined name is without a landed or bound address.
as a module: decl(symbol) -> text or None; place(text of the row, [lines]) ; undef(object)."""
import os,sys,re,subprocess
sys.path.insert(0,os.environ['KEEP']); A_=sys.argv[1:]; sys.argv[1:]=[]
import curetable as C, samebytes as SB
sys.path.insert(0,os.environ['S']+'/research/RS4/tools'); import declare as DC
def decl(sym):
    t=subprocess.run(['llvm-undname',sym],capture_output=True,text=True).stdout.strip().split('\n')[-1]
    t=re.sub(r'^(public|protected|private): ','',t); st='static ' in t[:8]; t=re.sub(r'^(static |virtual )','',t)
    if '__thiscall' in t or st: t=t.replace('__thiscall ','').replace('__cdecl ','',1 if st else 0)
    d=0; name_tpl=False                 # a template: '<' in the qualified name before the parameter list
    q=t
    while True:                          # drop the arguments of the parameter list: the last '(' at depth 0
        break
    i=0; k=None
    for i,c in enumerate(t):
        if c=='<' and not t[:i].endswith('operator'): d+=1
        elif c=='>' and not t[:i].endswith(('operator','-')): d-=1
        elif c=='(' and d==0 and not t[:i].endswith('operator'): k=i; break
    if k is None: return None
    head=t[:k]; m=re.search(r'(\S+)$',re.sub(r'<[^<>]*>','',re.sub(r'<[^<>]*>','',re.sub(r'<[^<>]*>','',re.sub(r'<[^<>]*>','',re.sub(r'<[^<>]*>','<>',head))))))
    # the name part: after the return type; it is a template when a '<' stands in it
    d=0; s=0
    for i,c in enumerate(head):
        if c=='<': d+=1
        elif c=='>': d-=1
        elif c==' ' and d==0 and not head[i:].startswith((' new',' delete')): s=i+1
    nm=head[s:]
    if 'operator ' in head and d==0 and re.search(r'operator [a-z]',head): return None      # conversion operators: not tried
    if '<' not in re.sub(r'operator\s*[<>=!\-]+','operator',nm): return None
    d=0; j=-1      # a member template of a class template: 'template <> template <>' and no explicit arguments at the member's name
    for i,c in enumerate(nm):
        if c=='<': d+=1
        elif c=='>': d-=1
        elif c==':' and d==0: j=i
    two=sym[:3] not in('??0','??1') and '<' in nm[j+1:] and j>0 and '<' in nm[:j] and 'operator' not in nm
    if two: t=head[:s]+nm[:j+1]+nm[j+1:].split('<')[0]+t[k:]
    while '>>' in t and 'operator>>' not in t: t=t.replace('>>','> >')
    t=re.sub(r'\b(class|struct|enum|union) ','',t)      # 'template <> struct X * f()' would be read as a specialization of X
    if 'unnamed' in t or 'anonymous' in t: return None
    return 'template <> '*(2 if two else 1)+t+';'
def depth0(s,e):
    """the first place at or behind e that stands in no #if block"""
    d=0
    for m in re.finditer(r'^[ \t]*#[ \t]*(if|ifdef|ifndef|endif)\b.*\n?',s,re.M):
        if m.start()>=e and d==0: return e
        d+=-1 if m[1]=='endif' else 1
        if m.start()>=e and d==0: return m.end()
    return e
def ownstart(s,f):
    """start of the statement that defines the row's own function (0: not found)"""
    m=re.match(r'\?\??([A-Za-z_]\w*)(?:@([A-Za-z_]\w*))?',f.replace('??$','?').replace('??0','?',1).replace('??1','?',1)); n=m and m[1]
    if not n: return 0
    b=0
    for q in re.finditer(r'(?<!\w)%s\s*(?:<[^;{}()]*>)?\s*\('%re.escape(n),s):
        r=DC.scan(s,q.start())
        if r: b=DC.stmt_start(s,q.start())
    return b
def place(s,lines,how='inc',f=''):
    if how=='own':
        e=ownstart(s,f)
        if not e: return None
        return s[:e]+''.join(x+'\n' for x in lines)+s[e:]
    inc=[m for m in re.finditer(r'^[ \t]*#[ \t]*include.*\n(?:#endif.*\n)*',s,re.M)]
    if not inc: return None
    e=depth0(s,inc[-1].end()); return s[:e]+''.join(x+'\n' for x in lines)+s[e:]
def undef(p):
    o=C.HC.Obj(p); return {nm for nm,v,sc,ty,cl in o.sym.values() if sc==0 and nm.startswith('?')}
def judge(a,s,o='td'):
    """compile text s of row a -> (F, V, undefined names) or the compiler's text"""
    p=C.D+'/o/%s_%d.obj'%(o,os.getpid()); r=C.comptext(s,p,C.ent[a])
    if r is not True: return r
    F,V=C.read(p); return F,V,undef(p),C.rate(p,F)
def row(a,verbose=False):
    s=C.text(C.ent[a]); f=C.own(a,s); h=judge(a,s); F0,V0,U0,R0=h
    if f not in F0: return 'own not read'
    st=lambda F,h,g: g not in F or F[g][:2]==C.home(h).get(g,(0,0))[:2]
    todo=[(h,g) for h,g,b in C.P[a] if not st(F0,h,g)]; D=[(h,g,decl(g)) for h,g in todo]; T=[x for x in D if x[2]]; out=[]
    def one(L,how):
        t=place(s,[x[2]+'   // 0x'+x[0].upper() for x in L],how,f)
        if t is None: return None,'no place'
        r=judge(a,t,'tn')
        if isinstance(r,str): return None,re.findall(r'error \w+: .{0,150}',r)[:2] or r[-150:]
        F,V,U,R=r; own=F.get(f,(0,))[:2]==F0[f][:2]; worse=[n for n in R0 if R0[n] and not R.get(n,True)]+[n for n in R if n not in R0 and not R[n]]; nu=[n for n in U-U0 if n not in SB.AT]; gone=[x[0] for x in L if x[1] not in F]
        return own and V==V0 and not worse and not nu,('own '+('same' if own else 'CHANGED'),'tables '+('same' if V==V0 else 'CHANGED'),'worse',worse[:2],'undef',nu[:2],'gone',gone)
    def ev(L):
        r=one(L,'inc')
        if r[0]: return True,'inc'
        q=one(L,'own')
        if q[0]: return True,'own'
        return False,str(r[1])[:170]+' || '+str(q[1])[:170]
    if not T: return 'no template among %d'%len(todo)
    ok,w=ev(T)
    if ok: return ('cured %d of %d (%d templates) %s'%(len(T),len(todo),len(T),w),)
    out.append(w); good=[]
    if len(T)>1:
        for x in T:
            o2,w2=ev(good+[x])
            if o2: good.append(x)
            else: out.append(x[0]+' '+w2)
    return ('cured %d of %d (%d templates)'%(len(good),len(todo),len(T)),)+tuple(out)
if __name__=='__main__':
    for a in A_:
        r=row(a); print(a,r if isinstance(r,str) else '\n    '.join(r),flush=True)
