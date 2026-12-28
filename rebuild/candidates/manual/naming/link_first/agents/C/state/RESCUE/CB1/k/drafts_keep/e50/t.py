import os,sys,subprocess,re
from pathlib import Path
S=os.environ['S'];L=os.environ['L'];T=Path(S)/'cb1tmp/e50d'; H=[str(x) for x in Path(L+'/v12/kt').glob('head_*')][0]
os.environ.setdefault('FABLE_ROOT',H); sys.path.insert(0,H+'/tools/decomp_pipeline')
exec(open(T/'env.py').read())
P='''#define FABLE_RETAIL_CINITBASECLASS_VALIDATE
#include "engine/CInitBaseClass.h"
'''
C='#include "engine/CNetworkServer.h"\n'
s='#pragma optimize("s", on)\n'; e='#pragma optimize("", on)\n'
N='namespace { void* Make() { return new CNetworkServer; } }\n'
N0='namespace {\n#pragma inline_depth(0)\nvoid* Make() { return new CNetworkServer; }\n#pragma inline_depth()\n}\n'
D='namespace { void Drop(CNetworkServer* p) { p->CNetworkServer::~CNetworkServer(); } }\n'
F={'a_drop_then_make':P+C+s+D+e+N,'b_drop_then_make0':P+C+s+D+e+N0,'c_class_s_drop':P+s+C+D+e+N0,'d_make0_drop':P+C+N0+s+D,'e_drop_s_end':P+C+s+D+e+N0+s,
'f_expl_ctor':P+'class CNetworkServer : public CInitBaseClass { public: CNetworkServer() {} };\n'+s+N,
'g_expl_ctor_sclass':P+'class CNetworkServer : public CInitBaseClass { public: inline CNetworkServer(); };\ninline CNetworkServer::CNetworkServer() {}\n'+s+N,
'h_expl0':P+'class CNetworkServer : public CInitBaseClass { public: CNetworkServer() {} };\n'+s+N0,
'i_dtor':P+'class CNetworkServer : public CInitBaseClass { public: CNetworkServer() {} };\n'+s+D+e+N0,
'j_virtualdel':P+C+s+'namespace { void Del(CNetworkServer* p) { delete p; } }\n'+e+N0,
'm_basecopy':P+C+'namespace { void* CopyBase(const CInitBaseClass& o) { return new CInitBaseClass(o); } }\n'+s+'namespace { void* Copy(const CNetworkServer& o) { return new CNetworkServer(o); } }\n'+e+N0,
'n_basecopy2':P+C+'namespace { void* CopyBase0(const CBaseClass& o) { return new CBaseClass(o); }\nvoid* CopyBase(const CInitBaseClass& o) { return new CInitBaseClass(o); } }\n'+s+'namespace { void* Copy(const CNetworkServer& o) { return new CNetworkServer(o); } }\n'+e+N0,
'o_all':'#define FABLE_RETAIL_CINITBASECLASS_UNINITIALISE\n#define FABLE_RETAIL_CINITBASECLASS_INLINE_UNINITIALISE_PASS32\n#define FABLE_RETAIL_CINITBASECLASS_INLINE_DESTRUCTOR_PASS32\n#define FABLE_RETAIL_CBASECLASS_INLINE_DESTRUCTOR_PASS32\n'+P+'namespace { void* CopyBase(const CInitBaseClass& o) { return new CInitBaseClass(o); } }\n#pragma inline_depth(1)\n'+C+s+'namespace { void* Copy(const CNetworkServer& o) { return new CNetworkServer(o); } }\n#pragma inline_depth()\n'+e+N0,
'p_nobase':'#define FABLE_RETAIL_CINITBASECLASS_UNINITIALISE\n#define FABLE_RETAIL_CINITBASECLASS_INLINE_UNINITIALISE_PASS32\n#define FABLE_RETAIL_CINITBASECLASS_INLINE_DESTRUCTOR_PASS32\n'+P+'namespace { void* CopyBase(const CInitBaseClass& o) { return new CInitBaseClass(o); } }\n#pragma inline_depth(1)\n'+C+s+'namespace { void* Copy(const CNetworkServer& o) { return new CNetworkServer(o); } }\n#pragma inline_depth()\n'+e+N0,
'q_sizeof':P+C+s+'enum { X = sizeof(CNetworkServer()) };\n'+e+N0,
'r_extern':P+C+s+'extern CNetworkServer g; void* G() { return &g; }\n'+e+N0,
's_derived':P+C+s+'struct Probe : CNetworkServer { }; enum { X = sizeof(Probe) };\n'+e+N0,
't_mfp':P+C+s+'typedef void (CNetworkServer::*F)() const; namespace { F GetF() { return &CNetworkServer::Validate; } }\n'+e+N0,
'u_typeid':P+'#include <typeinfo.h>\n'+C+s+'namespace { const void* T(CNetworkServer* p) { return &typeid(*p); } }\n'+e+N0,
'w_throwctor':P+C+s+'namespace { void* MakeArr() { return new CNetworkServer[2]; } }\n'+e+N0,
'x_dtorobj':P+C+s+'namespace { void Take(CNetworkServer) { } }\n'+e+N0,
'y_catch':P+C+s+'namespace { struct M { CNetworkServer s; M(); }; void DropM(M* m) { m->~M(); } }\n'+e+N0,
'z_union':P+C+s+'namespace { struct Q : CNetworkServer { Q(); ~Q(); }; Q::~Q() {} }\n'+e+N0,
'k_local':P+C+s+'namespace { struct Probe : CNetworkServer { Probe(); }; Probe::Probe() {} }\n'+e+N0}
only=sys.argv[1:]
for k,t in F.items():
    if only and k not in only: continue
    c=T/(k+'.cpp'); o=T/(k+'.obj'); o.unlink(missing_ok=True); c.write_text(t)
    r=V.cl(['-I'+H+'/rebuild/include','/nologo','/c','/O2','/Oy','/W3','/Fo%s'%o,str(c)],env)
    if not o.exists(): print(k,'FAIL',r.stdout[-300:]); continue
    h=subprocess.run(['llvm-readobj','--sections','--section-symbols',str(o)],capture_output=True,text=True).stdout
    out=[]
    for x in h.split('  Section {')[1:]:
        if 'Name: .text' not in x: continue
        a=re.search(r'IMAGE_SCN_ALIGN_(\d+)BYTES',x)[1]; z=re.search(r'RawDataSize: (\d+)',x)[1]; n=[m for m in re.findall(r'Name: (\S+)',x) if m!='.text']; out.append('%s/%s/%s'%(n[-1][:26] if n else '?',z,a))
    print(k,' '.join(out))
