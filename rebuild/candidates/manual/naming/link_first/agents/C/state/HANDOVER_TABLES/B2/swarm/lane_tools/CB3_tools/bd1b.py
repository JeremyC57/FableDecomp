# bd1b.py: C_BASEDTOR_1, the scalar deleting destructors: the row's own struct derives from CBaseClass and calls its destructor by name; two rows of an own destructor get the base CBaseClass
import os,sys,re,subprocess; L=os.environ['L']; src=open(L+'/tools/prhome.py').read().split("R9,RB=ref(")[0]; sys.argv=['x','C_PREDBASE_1']; exec(src); os.chdir(os.environ['W'])
R='004cb780 005d9f50 006953c0 006954d0 00695540 006955b0 006e1ad0 007a6be0 00aab9a0 00aacf70 004c7000 00aad0d0'.split()
def text(a):
    t=open('rebuild/src/compiled/'+ent[a]['Source'],encoding='latin-1',newline='').read().replace('\r','')
    if a in R:
        t,n=re.subn(r'struct (\w+) \{ void Dtor\(\); void\* ScalarDeletingDestructor\(unsigned flags\); \};\n',r'#include "engine/CBaseClass.h"\nstruct \1 : CBaseClass { void* ScalarDeletingDestructor(unsigned flags); };\n',t); assert n==1,a
        t,n=re.subn(r'    this->Dtor\(\);\n','    CBaseClass::~CBaseClass();             // 0x0099A2E0\n',t); assert n==1,a; return t
    i=t.index('struct CBase_0099a2e0 {'); j=t.index('};\n',i)+3; pad=int(re.search(r'_body\[0x(\d)\]',t)[1],16)-4
    t=t[:i]+t[j:].lstrip('\n'); t=t.replace(' : CBase_0099a2e0 {\n',' : CBaseClass {              // ~CBaseClass 0x0099A2E0\n'+(f'    unsigned char _body[{pad}];             // +0x4\n' if pad else ''))
    c='CSharedOwner_00a006e0' if a=='00a006e0' else 'CBase_0099a2e0_Derived_00ba7f40'
    t=t.replace(f'struct {c} : CBaseClass {{',f'struct __declspec(novtable) {c} : CBaseClass {{')   # Fable.exe's function stores no class table of its own
    k=t.index('struct SSharedBlock' if a=='00a006e0' else 'struct SCountBlock'); return t[:k]+'#include "engine/CBaseClass.h"\n\n'+t[k:]
if __name__=='__main__':
  for a in (sys.argv2 if hasattr(sys,'argv2') else R+['00a006e0','00ba7f40']):
    q=f'{L}/nv/{a}.b.cpp'; o=q[:-3]+'obj'; open(q,'w',encoding='latin-1').write(text(a)); f=(ent[a].get('CompilerFlags') or '').split()
    for x,y in((q,o),('rebuild/src/compiled/'+ent[a]['Source'],f'{L}/nv/{a}.bh.obj')):
        if os.path.exists(y): os.remove(y)
        r=subprocess.run(['nice','python3','-I',os.environ['LT']+'/c32x/fx/cc.py',x,y]+f,capture_output=True,text=True)
    if not os.path.exists(o): print(a,'COMPILE',(r.stdout+r.stderr)[-600:]); continue
    b,n=g(f'{L}/nv/{a}.bh.obj'),g(o); print(a,f,{k:(v[0].hex()[:12],len(v[0]),[x for _,x,_ in v[1]]) for k,v in n.items()},'HEAD',list(b),'bytes',[b[x][0]==n[y][0] for x,y in zip(b,n)])
