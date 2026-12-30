# mkown.py: sources of C_OWNNAMES_1 that need no compile trial of their own: include rows of the deleting destructors, 00af2330, header CPSCBase.h, 00df0b70, 00cdb360, 00cdb3c0, 00dfa0b0, 00e00610
import os,glob,re
O=os.environ['L']+'/in/C_OWNNAMES_1/'
def path(r): return glob.glob(f'rebuild/src/compiled/*/*/*_{r}.cpp')[0]
def f(r): return open(path(r),encoding='latin-1',newline='').read().replace('\r\n','\n')
def w(r,t): open(O+'src/'+r+'.cpp','w',encoding='latin-1',newline='').write(t)
def s(t,*p):
    for a,b in p: assert t.count(a)==1,(a,t.count(a)); t=t.replace(a,b)
    return t
G=[('00af2360','NParticleEngine::CParticleUpdateParamCallback<unsigned long, unsigned long>','??_G?$CParticleUpdateParamCallback@KK@NParticleEngine@@UAEPAXI@Z',30,'0x0129F3E4','~CBaseClassNonCopyable 0x0099A300, operator delete 0x00BFE9BC','FableWin.pdb','00af2330','constructor 0x00AF2330'),
('00b0f3a0','NParticleEngine::CRandomAcceleration','??_GCRandomAcceleration@NParticleEngine@@UAEPAXI@Z',28,'0x0129FC08','~CBaseClassNonCopyable 0x0099A300, NParticleEngine::CRandomAcceleration::operator delete 0x00AF8620','Ego_r.pdb and FableWin.pdb','00b0a210','constructor 0x00B0A210'),
('00b4b6c0','CEnginePrimitiveManager2DParticleGroup','??_GCEnginePrimitiveManager2DParticleGroup@@UAEPAXI@Z',30,'0x012A22D0','~CBaseClassNonCopyable 0x0099A300, operator delete 0x00BFE9BC','FableWin.pdb','00b4ac10','CEnginePrimitiveRenderer2D constructor 0x00B4AC10, which makes the object'),
('00bb1df0','CParticleSimulationRenderData','??_GCParticleSimulationRenderData@@UAEPAXI@Z',30,'0x012A56B0','~CBaseClassNonCopyable 0x0099A300, operator delete 0x00BFE9BC','FableWin.pdb','00bb1db0','constructor 0x00BB1DB0'),
('00bb6cc0','CEnginePrimitiveManagerWeatherMask','??_GCEnginePrimitiveManagerWeatherMask@@UAEPAXI@Z',30,'0x012A5780','~CBaseClassNonCopyable 0x0099A300, operator delete 0x00BFE9BC','FableWin.pdb','00bb6a30','constructor 0x00BB6A30'),
('00bbd480','CEngineSubPrimitiveParticleGroup','??_GCEngineSubPrimitiveParticleGroup@@UAEPAXI@Z',28,'0x012A5BB0','~CBaseClassNonCopyable 0x0099A300, CEngineSubPrimitiveBase::operator delete 0x00BEB550','FableWin.pdb','00bbbdb0','constructor 0x00BBBDB0'),
('004016b0','CDiskFileWin32','??_GCDiskFileWin32@@UAEPAXI@Z',51,'0x0122D06C','CDiskFileWin32::Close 0x0099A920, ~CWideString 0x0099B510, ~CBaseClassNonCopyable 0x0099A300, operator delete 0x00BFE9BC','Ego_r.pdb and FableWin.pdb','009a3460','ReadTextFileIntoArray 0x009A3460, which makes the object (0x00401630, the destructor, uses the same unit)'),
('00e00660','NScript::CQ_TraderConflictGoodScript','??_GCQ_TraderConflictGoodScript@NScript@@UAEPAXI@Z',40,'0x012DEAC8','~vector<CScriptThing> 0x008AC970, ~CScriptBase 0x00CBD510, operator delete 0x00BFE9BC','Ego_d.pdb','00dfa0b0','constructor 0x00DFA0B0')]
def gen():
    for r,c,n,z,vt,cal,pdb,par,pt in G:
        w(r,f"""// {c}::`scalar deleting destructor'(unsigned int flags) -- run the destructor, then free the object when bit 0 of flags is set
// Leaf: {n}
// Retail: Fable.exe (TLC, VC7.1) @ 0x{r.upper()}, {z} bytes. Callees: {cal}.
// Identity: slot 0 of the class table {vt} in Fable.exe, whose type descriptor names this class; the name is in {pdb}.
// Unit (Option S): the compiler generates this function beside the class table and it has no text of its own. The unit of the {pt} emits it.
#include "../{path(par)[8:]}"
""")
    h=O+'ov/engine/CPSCBase.h'; t=open('rebuild/include/engine/CPSCBase.h',encoding='latin-1',newline='').read(); nl='\r\n' if '\r\n' in t else '\n'; t=t.replace('\r\n','\n')
    t=s(t,('template<class K,class V>class CParticleUpdateParamCallback:public CBaseClassNonCopyable {\npublic:\n','''template<class K,class V>class CParticleUpdateParamCallback:public CBaseClassNonCopyable {
public:
#ifdef FABLE_RETAIL_CPARTICLEUPDATEPARAMCALLBACK_CTOR
 // Opt-in (row 0x00AF2330): the constructor as a declaration; FableWin.pdb ??0?$CParticleUpdateParamCallback@KK@NParticleEngine@@QAE@XZ. No layout change.
 CParticleUpdateParamCallback();
#endif
''')); open(h,'w',encoding='latin-1',newline='').write(t.replace('\n',nl))
    t=f('00af2330'); i=t.index('class CBaseClassNonCopyable {'); hd=t[:i]
    hd=s(hd,('// Leaf: ??0CParticleUpdateParamCallback@\n','// Leaf: ??0?$CParticleUpdateParamCallback@KK@NParticleEngine@@QAE@XZ\n'))
    hd=hd.replace('// CParticleUpdateParamCallback::CParticleUpdateParamCallback() -- base CBase() then',"// NParticleEngine::CParticleUpdateParamCallback<unsigned long, unsigned long>::CParticleUpdateParamCallback() -- base CBaseClassNonCopyable(), then")
    hd+='// Name: FableWin.pdb; the type descriptor of the class table 0x0129F3E4 is .?AV?$CParticleUpdateParamCallback@KK@NParticleEngine@@.\n'
    w('00af2330',hd+'''#define FABLE_RETAIL_CPARTICLEUPDATEPARAMCALLBACK_IMPLICIT_DTOR
#define FABLE_RETAIL_CPARTICLEUPDATEPARAMCALLBACK_CTOR
#include "engine/CPSCBase.h"

namespace NParticleEngine {
template <class K, class V> CParticleUpdateParamCallback<K, V>::CParticleUpdateParamCallback() : CBaseClassNonCopyable()
{
}
template CParticleUpdateParamCallback<unsigned long, unsigned long>::CParticleUpdateParamCallback();
}
''')
gen()
