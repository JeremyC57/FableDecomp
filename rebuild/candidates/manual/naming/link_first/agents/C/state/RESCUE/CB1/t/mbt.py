# mbt.py ROW...: in tree $L/mbt tries the small cures one after the other; keeps one when the row stays equal and its used differing copies get fewer
from lib import *
import warnings; warnings.simplefilter('ignore')
def run(a):
    r=subprocess.run(['python3',L+'/t/eqall2.py',a],capture_output=True,text=True,env=dict(os.environ,EQJ='1')).stdout
    if 'equal 1 of 1' not in r: return None,r.strip()[-250:]
    q=subprocess.run(['python3',L+'/t/usedcopies.py',L+'/v12/cx',a],capture_output=True,text=True).stdout
    return sorted({l.split('\t')[1] for l in q.split('\n') if l.startswith(a)}),q
def merase(t): return t if 'STLP_MAP' not in t or 'MERASE_DECL' in t else re.sub(r'^(#define FABLE_RETAIL_STLP_MAP\b[^\n]*\n)',r'\1#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY                    // 0x00CD344A\n',t,1,re.M)
def merase2(t): return t if 'MERASE_DECL' in t else re.sub(r'^(#define FABLE_RETAIL_NSCRIPT\b[^\n]*\n)',r'\1#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY                    // 0x00CD344A\n',t,1,re.M)
def dt(c,h):
    def f(t):
        if re.search(r'%s::~%s\('%(c,c),t):
            return t
        return re.sub(r'^((?:FABLE_FORCE)?(?:INLINE|inline) NScript::%s::%s\([^\n]*\n)'%(c,c),r'\1inline NScript::%s::~%s() { }                         // %s\n'%(c,c,h),t,1,re.M)
    return f
def mv(t):
    m=re.search(r'^inline NScript::CIsThingConscious::~CIsThingConscious\(\) \{\}\n',t,re.M)
    if not m: return t
    u=t[:m.start()]+t[m.end():]; i=u.index('#pragma inline_depth()\n#endif\n',m.start())+len('#pragma inline_depth()\n#endif\n'); return u[:i]+m[0]+u[i:]
def st(t): return re.sub(r'^#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR[^\n]*\n','',t,1,re.M)
def cp(t): return re.sub(r'^template <> CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer\(\);[^\n]*\n','',t,1,re.M)
def cp2(t): return re.sub(r'^class CScriptGameResourceObjectMovieBase;\n','',cp(t),1,re.M)
def end(c,h):
    def f(t):
        if re.search(r'%s::~%s\('%(c,c),t) or not re.search(r'%s\('%c,t): return t
        return t.rstrip('\n')+'\n\n// Defined after its use: retail calls the destructor %s here and expands it in the deleting destructor.\ninline NScript::%s::~%s() { }\n'%(h,c,c)
    return f
C=[('merase',merase),('merase2',merase2),('alive',dt('CIsThingAlive','0x00E241B0')),('consc',dt('CIsThingConscious','0x00EF7AB0')),('mv',mv),('scripted',st),('ptr',cp2),('aliveend',end('CIsThingAlive','0x00E241B0')),('conscend',end('CIsThingConscious','0x00EF7AB0'))]
for a in sys.argv[1:]:
    p=W+'/'+src(a); b,q=run(a); done=[]
    if b is None: print(a,'START NOT EQUAL',q); continue
    s=b
    for n,f in C:
        if not b: break
        t0=open(p,encoding='latin1').read(); t1=f(t0)
        if t1==t0: continue
        open(p,'w',encoding='latin1').write(t1); r,q=run(a)
        if r is None or not len(r)<len(b): open(p,'w',encoding='latin1').write(t0); done.append('-%s(%s)'%(n,'row differs' if r is None else ' '.join(r)))
        else: b=r; done.append('+'+n)
    print(a,'start',' '.join(s),'| left',' '.join(b),'|',' '.join(done),flush=True)
