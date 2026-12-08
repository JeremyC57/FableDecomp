// CCountedPointer<NParticleEngine::CPSCManager>::Reset(CPSCManager* data) -- drop the current share (destroying the PSC manager on the last reference), then adopt data with a fresh count block
// Leaf: ?Reset@?$CCountedPointer@VCPSCManager@NParticleEngine@@@@QAEXPAVCPSCManager@NParticleEngine@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AECC30, 103 bytes, thiscall, `ret 4`. Stores DeleteData 0x00AECBF0.
// Name (NFB9 2026-12-08, run dd2_psc; was the stand-in CCountedPointer_00aecbf0::Reset with a local count-block model): Ego_r.pdb 0x00AB0990 and
//   FableWin.pdb 0x02EF8050 ?Reset@?$CCountedPointer@VCPSCManager@NParticleEngine@@@@QAEXPAVCPSCManager@NParticleEngine@@@Z, the spelling its one caller
//   NParticleEngine::Initialise 0x00AEBE20 already binds (two calls, 0x00AEBE86 / 0x00AEBE94); the body stores
//   CCountedPointer<CPSCManager>::DeleteData 0x00AECBF0 (Ego_r 0x00AB0970 + FableWin 0x02EF8CB0) as the count block's DeleteFunc.
// Shape: engine/CCountedPointer.h Reset (the 0x0069C3D0 / 0x009A7510 / 0x00AECCC0 recipe). The DeleteData COMDAT this TU instantiates is 0x00AECBF0's
//   body: CPSCManager / CRegisteredPSCInfo declared as in that row (Ego_r.pdb, no engine header), ~vector declared only (FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE).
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

#include "engine/CCountedPointer.h"

template void CCountedPointer<NParticleEngine::CPSCManager>::Reset(NParticleEngine::CPSCManager*);
