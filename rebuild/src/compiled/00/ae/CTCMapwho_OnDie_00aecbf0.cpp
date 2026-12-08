// CCountedPointer<NParticleEngine::CPSCManager>::DeleteData(void* data) -- the counted pointer's per-type deleter for the PSC manager: destroy it (its registered-PSC vector) and free it
// Leaf: ?DeleteData@?$CCountedPointer@VCPSCManager@NParticleEngine@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AECBF0, 23 bytes (+ int3 padding), static __fastcall (the object in ecx), plain `ret`.
// Name (NFB9 2026-12-08, run dd2_psc; was the made-up `?CTCMapwho_OnDie@@YIXPAVCTCMapwho@@@Z` with a local CTCMapwho stand-in): Ego_r.pdb 0x00AB0970
//   and FableWin.pdb 0x02EF8CB0 ?DeleteData@?$CCountedPointer@VCPSCManager@NParticleEngine@@@@SIXPAX@Z (one name per address in each PDB).
// Identity: its one retail reference is `mov dword ptr [eax+4], 0x00AECBF0` at 0x00AECC80 in Reset 0x00AECC30 (Ego_r 0x00AB0990 + FableWin 0x02EF8050),
//   called by NParticleEngine::Initialise 0x00AEBE20 on the global PPSCManager 0x013D2E24 after `new` 0x10 + ??0CPSCManager 0x00AF2970.
// Callee: 0x00AECA80, the landed ~vector<pair<CCharString, NParticleEngine::CRegisteredPSCInfo> > (its Leaf). CPSCManager is one
//   CVectorMap<CCharString, CRegisteredPSCInfo> (Ego_r.pdb RegisteredPSCs; retail 0x10 = the `new`); ~CPSCManager -> ~CVectorMap -> ~CArray add nothing
//   and are inline here, so the call is the vector's out-of-line destructor (0x00AECA80's other callers: the ??_G 0x00AECB60 and three unreferenced
//   `jmp 0x00AECA80` thunks 0x00AECB30 / 40 / 50, the wrapper levels; see the 0x00AECA80 row). Not an ICF fold: one name per address in each PDB, and
//   the body differs from the sibling DeleteData 0x00AECCA0 (whose call is ~CParticleEmitterDatabase 0x00AECB80).
// Shape: the shared CCountedPointer<T>::DeleteData body `delete static_cast<T*>(data)`, explicit instantiation of the member alone (the 0x00443500 /
//   0x00AECCA0 form). CPSCManager / CRegisteredPSCInfo have no engine header: declared here from Ego_r.pdb (RegisteredPSCs CVectorMap +0; CRegisteredPSCInfo
//   AllocFunc +0, ComponentType +4, GUIName +8), the map from engine/CVectorMap.h; FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE declares ~vector only.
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

template void FABLE_FASTCALL CCountedPointer<NParticleEngine::CPSCManager>::DeleteData(void*);
