// NParticleEngine::CPSCManager::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x00AECA80, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCPSCManager@NParticleEngine@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AECB60, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object Debug/particle_engine.obj, symbol 157); one PDB set is enough.
// Callees: ??1?$vector@U?$pair@VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@@std@@V?$allocator@U?$pair@VCCharString@@VCRegisteredPSCInfo@NParticleEngine@@@std@@@2@@std@@QAE@XZ 0x00AECA80, operator delete 0x00BFE9BC.
// Was the stand-in ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
// ~CPSCManager -> ~CVectorMap -> ~CArray add nothing and are inline here, so the call is the vector's out-of-line destructor (as in the landed DeleteData 0x00AECBF0;
//   the wrapper levels are the unreferenced `jmp 0x00AECA80` thunks 0x00AECB30 / 40 / 50). CPSCManager has no engine header: declared as in 0x00AECBF0.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "fable_string.h"
#include "engine/CVectorMap.h"

namespace NParticleEngine {
class CPSCBase;
enum EPSCType { };
class CRegisteredPSCInfo {                                     // Ego_r.pdb, 12 bytes
public:
    CPSCBase* (*AllocFunc)();                                  // +0x0
    EPSCType ComponentType;                                    // +0x4
    CCharString GUIName;                                       // +0x8
};
class CPSCManager {                                            // Ego_r.pdb; retail 0x10 bytes
public:
    CVectorMap<CCharString, CRegisteredPSCInfo> RegisteredPSCs; // +0x0
};
}

namespace {
void EmitCPSCManagerDeletingDestructor(NParticleEngine::CPSCManager* p)
{
    p->~CPSCManager();
}
}
