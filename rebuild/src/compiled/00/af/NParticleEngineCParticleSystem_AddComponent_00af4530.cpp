// NParticleEngine::CParticleSystem::AddComponent(const CCharString& typeName, const unsigned long& instanceName, bool enabled, bool unused) -- create a component of the named type through the component factory, attach it to this system, wrap it in a component instance and insert it into the component map at the upper bound of its type
// Leaf: ?AddComponent@CParticleSystem@NParticleEngine@@QAEAAVCPSCBase@2@ABVCCharString@@ABK_N2@Z
// NF553 (2026-11-30; R522-7 renames inside the row-local models): CCharString is the global class (the PDB spelling
//   ?AddComponent@CParticleSystem@NParticleEngine@@QAEAAVCPSCBase@2@ABVCCharString@@ABK_N2@Z, Ego_r.pdb / FableWin.pdb, which the table binds
//   here from 0x00AF4660; was the row-local NParticleEngine::CCharString, ...ABVCCharString@2@...). The two factory callees take the landed
//   PDB selves of their rows: 0x00AEAB00 ?GetPSCManager@NParticleEngine@@YIAAVCPSCManager@1@XZ (was the stand-in static
//   ?Get@CPSCFactory@NParticleEngine@@SAPAV12@XZ; no argument, so __fastcall v __cdecl changes no byte) and 0x00AF28C0
//   ?AllocatePSC@CPSCManager@NParticleEngine@@QAEPAVCPSCBase@2@ABVCCharString@@@Z (was ?CreateComponent@CPSCFactory@...). Bytes unchanged.
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members Object->Data are the header CCountedPointer's (same offsets); the local SCountBlock (= CCPPointerInfo) members Count->RefCount, Destroy->DeleteFunc, Object->Data are the header CCPPointerInfo's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF4530, 298 bytes, `ret 10h`. PDB: ?AddComponent@CParticleSystem@NParticleEngine@@QAEAAVCPSCBase@2@ABVCCharString@@ABK_N2@Z
//   (returns the component by reference; the fourth argument is not read by the retail body).
// Callees: the component factory getter 0x00AEAB00 (returns the global 0x013D2E24; catalogued "GFGetPreMainMemoryUsed") and
//   its create-by-name 0x00AF28C0 (descriptive names), CBaseClass::CBaseClass 0x0099A2D0 / ~CBaseClass 0x0099A2E0,
//   CCountedPointer<CPSCBase>::Reset(CPSCBase*) 0x00AF6010, CVectorMap<EPSCType, CComponentInstance>::UpperBound 0x00AF6120,
//   vector<pair<EPSCType, CComponentInstance> >::insert(iterator, const value_type&) 0x00AF7730, operator delete 0x00BFE9BC;
//   CPSCBase virtual slot 4 (+0x10, the component type).
// Layout: CComponentInstance (0x14, vtable 0x0129F478) = CBaseClass vptr, CCountedPointer<CPSCBase> Component +4
//   {Object, Info}, Enabled +0x0C (defaults true), InstanceName +0x10; CPSCBase.ParticleSystem +4; Components +0x0C.
// Shape: the instance is default-constructed then assigned (zero stores, then the out-of-line Reset); the map entry
//   `value_type(type, instance)` is the right-most argument of insert and is built before the UpperBound call (`type` is a
//   named local homed in the dead `enabled` slot); both the entry and the instance are destroyed inline (counted release
//   re-reading the block after the decrement, both words zeroed, then ~CBaseClass).
// Name fix (agentNF27, 2026-11-12, FAM10 NAME_FIXES): CCountedPointer is a global template (FableWin.pdb
//   ?Reset@?$CCountedPointer@VCPSCBase@NParticleEngine@@@@QAEXPAVCPSCBase@NParticleEngine@@@Z for 0x00AF6010, storing
//   DeleteData<NParticleEngine::CPSCBase> 0x00AF5CD0): the shared header is included at file scope here, so the later include inside
//   namespace NParticleEngine is a no-op (it had declared NParticleEngine::CCountedPointer, ?Reset@?$CCountedPointer@...@NParticleEngine@@).
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMVECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_INNER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CQUATERNION_PARTICLE_UPDATE
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CPARTICLE_CLEARPARTICLE
#define FABLE_RETAIL_CPARTICLESYSTEM
#define FABLE_RETAIL_CPARTICLESYSTEM_UPDATE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CVECTORMAP_PODIUM_UPPERBOUND
#define FABLE_RETAIL_CPARTICLESYSTEM_ADDCOMPONENT
#define FABLE_RETAIL_CPSCBASE_SETPARTICLESYSTEM
#define FABLE_RETAIL_CCOMPONENTINSTANCE_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET
#include "engine/CParticleSystem.h"
namespace std { template <> pair<NParticleEngine::EPSCType, NParticleEngine::CComponentInstance>* vector<pair<NParticleEngine::EPSCType, NParticleEngine::CComponentInstance> >::insert(pair<NParticleEngine::EPSCType, NParticleEngine::CComponentInstance>*, const pair<NParticleEngine::EPSCType, NParticleEngine::CComponentInstance>&); }   // 0x00AF7730, called out of line

namespace NParticleEngine {
class CPSCManager {
public:
    CPSCBase* AllocatePSC(const CCharString& typeName);              // 0x00AF28C0
};
CPSCManager& __fastcall GetPSCManager();                             // 0x00AEAB00

CPSCBase& CParticleSystem::AddComponent(const CCharString& typeName, const unsigned long& instanceName, bool enabled, bool)
{
    CPSCBase* component = GetPSCManager().AllocatePSC(typeName);
    component->SetParticleSystem(this);
    CComponentInstance instance;
    instance.Component.Reset(component);
    instance.Enabled = enabled;
    instance.InstanceName = instanceName;
    EPSCType type = component->GetComponentType();
    Components.insert(Components.UpperBound(type), std::pair<EPSCType, CComponentInstance>(type, instance));
    return *component;
}
}
