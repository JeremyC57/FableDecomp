"""rows whose variable has a wrong spelling: exit rows that define it, and users"""
import os,sys,re; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
def ed(a,*subs):
    fresh(a); t,n=rd(path(a))
    for x,y in subs: assert t.count(x)>=1,(a,x); t=t.replace(x,y)
    wr(path(a),t,n)
def body(a,x):  # offset of the first line of code containing x
    pass
ed('01229120',('    static CVectorMap<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > RegisteredComponentsByType;','private:\n    static CVectorMap<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > RegisteredComponentsByType;'))
ed('012289b0',('}\nstd::vector<CCharString> GForcedStaticMapUpdateList;','}\ntemplate <class T> class CArray : public std::vector<T> { };   // retail CArray<T>: the 12-byte STLport vector\nCArray<CCharString> GForcedStaticMapUpdateList;'))
ed('00699bf0',('extern CDefPointer<const CCameraModeDef> g_DefaultCameraModeDef;   // 0x013BA8D8','namespace { extern CDefPointer<const CCameraModeDef> DEFAULT_CAMERA_MODE_DEF; }   // 0x013BA8D8'),('g_DefaultCameraModeDef','DEFAULT_CAMERA_MODE_DEF'))
ed('0067f810',('#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_DECL_ONLY\n','#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_DECL_ONLY\n#include "stlport/fable_containers.h"\n'),
 ('struct CPrototypeVector {\n    CCountedPointer<CPhysicalPrimitiveBase>* m_pFirst;\n    CCountedPointer<CPhysicalPrimitiveBase>* m_pLast;\n    CCountedPointer<CPhysicalPrimitiveBase>* m_pEnd;\n};\n\nextern CPrototypeVector g_PrimitivePrototypes;   // 0x013BA888\n\n',''),
 ('class CPhysicalPrimitiveInit { public:\n','class CPhysicalPrimitiveInit { public:\n    static std::vector<CCountedPointer<CPhysicalPrimitiveBase> > RegisteredPrimitives;   // 0x013BA888\n'),
 ('CCountedPointer<CPhysicalPrimitiveBase>* it = g_PrimitivePrototypes.m_pFirst','std::vector<CCountedPointer<CPhysicalPrimitiveBase> >::iterator it = RegisteredPrimitives.begin()'),('g_PrimitivePrototypes.m_pLast','RegisteredPrimitives.end()'))
ed('0122ad80',('public:\n    static CArray<CCountedPointer<CParticleSimulation> > StaticParticleSims;','protected:\n    static CArray<CCountedPointer<CParticleSimulation> > StaticParticleSims;'))
ed('00b81450',('    static CArray<CCountedPointer<CParticleSimulation> > StaticParticleSims;   // 0x014378B8\n','protected:\n    static CArray<CCountedPointer<CParticleSimulation> > StaticParticleSims;   // 0x014378B8\npublic:\n'))
for a,g in (('008cff60',''),('008d0110','')):
    fresh(a); t,n=rd(path(a)); t,k=re.subn(r'^extern CCharString g_CCharString_013bafcc;',r'namespace { extern CCharString SThingNullName; }',t,flags=re.M); assert k==1
    j=t.index('namespace { extern CCharString SThingNullName'); t=t[:j]+t[j:].replace('g_CCharString_013bafcc','SThingNullName'); wr(path(a),t,n)
fresh('00b81d60'); t,n=rd(path('00b81d60')); i=t.index('inline void* operator new(unsigned int, void* where)'); j=t.index('void CEngineClothSimulationMeshBase::ClearParticleSims()')
t=t[:i]+'''#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY_ORIGINAL_USER_SPECIAL_MEMBERS_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#include "engine/CEngineClothSimulationMeshBase.h"

class CParticleSimulationRenderData { public:
    virtual void v00();
    virtual bool IsBusy();                   // slot 1 (+0x04)
};

class CParticleSimulation { public:
    void*                                          __vftable;    // +0x00
    CCountedPointer<CParticleSimulationRenderData> RenderData;   // +0x04
};

'''+t[j:]; t=t.replace('g_PendingReleaseParticleSims.push_back','StaticParticleSims.push_back').replace('ParticleSims.clear();\n}','ParticleSims.DeallocateMemory();\n}'); wr(path('00b81d60'),t,n)
fresh('0122a1c0'); t,n=rd(path('0122a1c0')); t='\n'.join(l.replace('g_CCharString_013bafcc','`anonymous namespace\'::SThingNullName') if l.startswith('//') else l for l in t.split('\n')); a='it keeps the landed name of the initializer row, which is made from its address.'; assert a in t; t=t.replace(a,'the static has its name from Ego_r.pdb and FableWin.pdb.'); wr(path('0122a1c0'),t,n)
