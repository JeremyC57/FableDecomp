"""srcdef.py: for every non-equal copy and for each landed row: where the object's source defines the class and the function, the text of both, and the
#pragma state there. work/srcdef.pkl {(function, object): dict}. Reads work/pp (clang -E). --show <function part> <object> prints one."""
import sys,os,pickle,re,gzip,subprocess,hashlib,collections as C,bisect
S=os.environ['S'];H=S+'/research/RS4/'
def undname(names):
    out={}; names=sorted(names)
    r=subprocess.run(['llvm-undname'],input='\n'.join(names)+'\n',capture_output=True,text=True).stdout
    for blk in r.split('\n\n'):
        w=blk.strip().split('\n')
        if len(w)>1: out[w[0]]=w[1]
    return out
def split(u):
    """demangled text -> [scope, ..., function] without template arguments kept beside: [(name, args)]"""
    m=re.search(r'__(thiscall|cdecl|stdcall|fastcall) ',u); t=u[m.end():] if m else u
    d=0;part='';P=[];i=0
    while i<len(t):
        c=t[i]
        if t.startswith('operator',i) :
            k=t.find('(',i+8+(2 if t.startswith('operator()',i) else 0)); part+=t[i:k]; i=k; break
        if t.startswith('`',i): k=t.find("'",i); part+=t[i:k+1]; i=k+1; continue
        if c=='<': d+=1
        elif c=='>': d-=1
        elif c=='(' and d==0 : break
        elif c==':' and d==0 and t[i:i+2]=='::': P.append(part); part=''; i+=2; continue
        part+=c; i+=1
    P.append(part); return [(re.sub(r'<.*$','',p) if not p.startswith('operator') else p,p) for p in P]
MARK=re.compile(r'^# (\d+) "([^"]*)"[^\n]*$',re.M); PRAG=re.compile(r'^[ \t]*#pragma (optimize|inline_depth|auto_inline|inline_recursion|intrinsic|function)\s*\(([^)\n]*)\)?',re.M)
class Src:
    def __init__(s,a):
        s.t=t=gzip.open(H+'work/pp/%s.i.gz'%a,'rt',errors='replace').read().replace('\r','')
        s.m=[(m.end(),int(m[1]),m[2]) for m in MARK.finditer(t)]; s.pos=[x[0] for x in s.m]; s.pr=[(m.start(),m[1],m[2].replace(' ','')) for m in PRAG.finditer(t)]; s.cls={}
    def where(s,p):
        i=bisect.bisect(s.pos,p)-1
        if i<0: return '?',0
        e,l,f=s.m[i]; return f,l+s.t.count('\n',e,p)-1
    def state(s,p):
        st={}
        for q,k,v in s.pr:
            if q>=p: break
            if k=='optimize':
                m=re.match(r'"(\w*)",(on|off)',v)
                if m:
                    if m[1]=='' : 
                        for c in list(st):
                            if c in 'styagpw': st.pop(c)
                        if m[2]=='off': st['all']='off'
                        else: st.pop('all',None)
                    else:
                        for c in m[1]: 
                            st[c]=m[2]
                            if c in 'st' and m[2]=='on': st.pop('ts'.replace(c,''),None)
            else: st[k]=v
        for k,v in(('inline_depth',''),('auto_inline','on'),('inline_depth','8')):
            if st.get(k)==v: st.pop(k)
        return ' '.join('%s=%s'%x for x in sorted(st.items()) if x[0] not in('intrinsic','function'))
    def brace(s,p):
        d=0
        for m in re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|[{}]').finditer(s.t,p):
            c=m[0]
            if c=='{': d+=1
            elif c=='}':
                d-=1
                if d==0: return m.end()
        return len(s.t)
    def classdefs(s,n):
        if n not in s.cls:
            L=[]
            for m in re.finditer(r'\b(class|struct|union)\s+(?:__declspec\s*\([^)]*\)+\s*)?(?:\w+\s*::\s*)*'+re.escape(n)+r'\s*(<[^{};()]*>\s*)?(:[^{};()]*)?\{',s.t):
                e=s.brace(m.end()-1); L.append((m.start(),e,(m[2] or '').strip(),(m[3] or '').strip()))
            s.cls[n]=L
        return s.cls[n]
    def func(s,parts):
        """[(start, end, 'in'|'out')] of the function's text"""
        n=parts[-1][0]; c=parts[-2][0] if len(parts)>1 else None; L=[]
        if n.startswith('operator'): pat=r'operator\s*'+r'\s*'.join(re.escape(x) for x in re.findall(r'\w+|[^\w\s]',re.sub(r'^operator','',n)))
        elif n.startswith('~'): pat=r'~\s*'+re.escape(n[1:])
        else: pat=r'(?<![~\w])'+re.escape(n)
        head=pat+r'\s*(?:<[^{};()]*>)?\s*\((?:[^(){};]|\((?:[^(){};]|\([^(){};]*\))*\))*\)\s*(?:const\b)?\s*(?:throw\s*\([^)]*\))?\s*(?::(?!:)[^{};]*)?\{'
        if c:
            for m in re.finditer(r'\b'+re.escape(c)+r'\s*(?:<[^{};()]*>)?\s*::\s*'+head,s.t): L.append((m.start(),s.brace(m.end()-1),'out'))
            for a,e,sp,b in s.classdefs(c):
                for m in re.compile(head).finditer(s.t,a,e): L.append((m.start(),s.brace(m.end()-1),'in'))
        else:
            for m in re.finditer(r'(?<!::)\b'+head if not n.startswith('operator') else head,s.t): L.append((m.start(),s.brace(m.end()-1),'out'))
        return L
LINEM=re.compile(r'^(#[^\n]*)$',re.M)
def clean(x): return re.sub(r'\s+',' ',LINEM.sub('',x)).strip()
def h(x): return hashlib.md5(clean(x).encode()).hexdigest()[:8]
def fn(f):
    f=f.replace('\\','/'); 
    if '/vc71rtm/include/' in f: return 'VC/'+f.split('/vc71rtm/include/')[1]
    return re.sub(r'^(\./)?(include/)?','',f)
def info(s,parts):
    d={}
    c=parts[-2][0] if len(parts)>1 else None
    F=s.func([p for p in parts]) if not parts[-1][0].startswith('`') else []
    if parts[-1][0].startswith('`') and 'destructor' in parts[-1][0] or 'dtor' in parts[-1][0]: F=s.func(parts[:-1]+[('~'+(c or ''),'')])
    if F:
        d['func']=[(fn(s.where(a)[0]),s.where(a)[1],k,h(s.t[a:e]),s.state(a),clean(s.t[a:e])[:700]) for a,e,k in F[:6]]
    if c:
        D=s.classdefs(c); d['cls']=[(fn(s.where(a)[0]),s.where(a)[1],sp,b,h(s.t[a:e]),s.state(a),clean(s.t[a:e])[:1500]) for a,e,sp,b in D[:4]]
    return d
if __name__=='__main__':
    R,fl=pickle.load(open(H+'work/copy.pkl','rb')); X=[r for r in R if r[3]!='equal']
    if '--show' in sys.argv:
        i=sys.argv.index('--show'); n=next(r[0] for r in X if sys.argv[i+1] in r[0]); U=undname([n]); 
        import pprint; print(U[n],split(U[n])); pprint.pprint(info(Src(sys.argv[i+2]),split(U[n])),width=180); sys.exit()
    U=undname({r[0] for r in X}); W=C.defaultdict(set)
    for r in X: W[r[2]].add(r[0]); W[r[1]].add(r[0])
    out={}; bad=0
    for ob in sorted(W):
        try: s=Src(ob)
        except FileNotFoundError: bad+=1; continue
        end=s.state(len(s.t))
        for n in W[ob]: out[(n,ob)]=dict(info(s,split(U.get(n,n))),end=end)
    pickle.dump((out,U),open(H+'work/srcdef.pkl','wb'))
    print(len(out),'pairs',bad,'objects without text; no class or function text found:',sum(not v.get('func') and not v.get('cls') for v in out.values()),'no function text',sum(not v.get('func') for v in out.values()))
