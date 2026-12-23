"""edit.py ROWFILE : kit E2_COPY_1. Every row stops defining its differing copy of another landed row's function. Starts from HEAD's text (refuses a file that differs from it). LF/CRLF and a missing last newline stay as at HEAD."""
import os,re,sys,glob,subprocess
W=os.environ['W'];L=os.environ['L'];os.chdir(W)
home={}
for l in open(L+'/COPY.txt'):
    q=l.rstrip('\n').split('\t'); home.setdefault(q[0],[]).append((q[8],re.search(r'home=(\w+)',q[5])[1]))
MAC={'?DeleteData@':'FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY','?push_back@':'FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26','?Update@':'FABLE_RETAIL_CPARTICLEUPDATEPARAMETERS_UPDATE_DECL_PASS26','?resize@':'FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY'}
def cut(t,a,b,new=''):   # from the unique text a to the end of the first b after it
    assert t.count(a)==1,(a,t.count(a)); i=t.index(a); j=t.index(b,i)+len(b); return t[:i]+new+t[j:]
def rep(t,a,b): assert t.count(a)==1,(a,t.count(a)); return t.replace(a,b)
def h_005fd9c0(t):
    t=cut(t,"#pragma auto_inline(off)\ntemplate <class _Tp, class _Alloc>\n__declspec(noinline) void vector<_Tp, _Alloc>::_M_insert_overflow","#pragma auto_inline(on)\n")
    return rep(t,"the growth members are\n//   same-TU noinline stand-ins (auto_inline off) that read x through its reference and never touch the empty tag, so\n//   the `__false_type()` temporaries are homed in the dead `name` argument slot, as retail.","the growth members are\n//   only declared (they are other landed rows); the `__false_type()` temporaries are homed in the dead `name` argument slot, as retail.")
def h_006c8730(t):
    t=cut(t,"// Same-TU stand-in for the out-of-line overflow 0x006C80E0","#pragma auto_inline(on)\n\n")
    return rep(t,"slot, which\n//   needs the overflow's same-TU noinline stand-in that never reads the tag).","slot;\n//   the overflow is only declared, it is the landed row 0x006C80E0).")
def h_006d6870(t): return cut(t,"void* FindRef_CHeroAbilityStatWeight_GetParameter_1();","#pragma auto_inline(on)\n")
def h_00787e12(t): return cut(t,"void LookAtSink_s7(","#pragma auto_inline(on)\n")
def h_007e2f00(t): return cut(t,"void* FindRef_C3DVector_Rotate_0();","#pragma auto_inline(on)\n")
def h_009130d0(t): return cut(t,"bool CAIStateGroup_FlyingThingBase::GetRandomFlightPos(","    return true;\n}\n","// GetRandomFlightPos (0x00912700) is only declared here: it is another landed row.\n")
def macro(a,t,p):
    syms=home[a]; key=[k for k in MAC if syms[0][0].startswith(k)][0]; m=MAC[key]; what=key[1:-1]
    note='#define %s   // only declared: %s is %s\n'%(m,what,', '.join('0x'+h.upper() for h in sorted({x[1] for x in syms})))
    new=p.split('\n'); i=[n for n,x in enumerate(new) if x.startswith('#define '+m)]; assert len(i)==1
    q=t.split('\n')
    assert new[:i[0]]==q[:i[0]] and new[i[0]+1:]==q[i[0]:],'proven file has more edits'
    k=i[0]
    if k==0: k=min(n for n,x in enumerate(q) if x.startswith(('#include','#define FABLE')))   # not in front of the row's head comment
    q.insert(k,note[:-1]); return '\n'.join(q)
for a in open(sys.argv[1]).read().split():
    f=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a); assert len(f)==1; f=f[0]
    hb=subprocess.run(['git','show','HEAD:'+f],capture_output=True).stdout.decode('utf-8'); now=open(f,'rb').read().decode('utf-8')
    crlf='\r\n' in now; assert now.replace('\r\n','\n')==hb.replace('\r\n','\n'),a+' differs from HEAD'
    t=now.replace('\r\n','\n'); fn=globals().get('h_'+a)
    n=fn(t) if fn else macro(a,t,open(os.environ['S']+'/research/RS4/proven/%s.cpp'%a,encoding='utf-8').read().replace('\r\n','\n'))
    open(f,'wb').write((n.replace('\n','\r\n') if crlf else n).encode('utf-8'))
print('edited')
