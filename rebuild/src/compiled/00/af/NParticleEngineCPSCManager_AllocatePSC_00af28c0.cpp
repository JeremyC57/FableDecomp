// NParticleEngine::CPSCManager::AllocatePSC(const CCharString& name) -- look the component class name up in the registered-PSC vector map and return a fresh component from its registered allocator, or null for an unknown name
// Leaf: ?AllocatePSC@CPSCManager@NParticleEngine@@QAEPAVCPSCBase@2@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF28C0, 73 bytes (+7 int3 padding), __fastcall `ret 4`.
// Identity: FableWin.pdb / Ego_r.pdb name `?AllocatePSC@CPSCManager@NParticleEngine@@QAEPAVCPSCBase@2@ABVCCharString@@@Z`
//   (Ego_r 0x00AB5BB0, right before RegisterPSC); the body calls the registered AllocFunc (+4 of the 16-byte entry).
//   Catalog "CVectorMap_FindEntry" is descriptive.
// Callees: CVectorMap<CCharString, CRegisteredPSCInfo, CKeyPairCompareLess<...> >::LowerBound @ 0x00AF3000 (landed),
//   CBasicString<char>::operator< @ 0x00429950 (behind the inline CCharString::operator<), the entry's AllocFunc.
// Layout: CPSCManager is one CVectorMap (RegisteredPSCs, the landed ctor 0x00AF2970): STLport vector {first, last, end},
//   the empty Compare at +0xc, Dirty at +0xd; entry pair<CCharString, CRegisteredPSCInfo> (AllocFunc +4, ComponentType +8,
//   GUIName +0xc).
// Shape: the map's inline Find (`it = LowerBound(key); if (it == end() || Compare(key, *it)) return end();`) -- the end
//   pointer read once after the call and shared by both tests; the inline CCharString::operator< tests the same block,
//   a null left (the key), a null right, then calls the block compare. The block compare's body is in view and noinline
//   (fable_string.h, FABLE_RETAIL_CBASICSTRING_LESS_BODY): VC7.1 then knows the call writes no memory and keeps the end pointer in esi for the
//   caller's `it != end` test (a declaration-only callee reloads [this+4]). The found path is the fall-through
//   (`if (it != end) return AllocFunc(); return 0;`).
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/NParticleEngine_CRegisteredPSCInfo.h"
#include "engine/CVectorMap.h"

namespace NParticleEngine {
class CPSCManager {
public:
    CVectorMap<CCharString, CRegisteredPSCInfo> RegisteredPSCs;   // +0x00
    CPSCBase* AllocatePSC(const CCharString& name);
};

CPSCBase* CPSCManager::AllocatePSC(const CCharString& name)
{
    CVectorMap<CCharString, CRegisteredPSCInfo>::iterator it = RegisteredPSCs.Find(name);
    if (it != RegisteredPSCs.end())
        return it->second.AllocFunc();
    return 0;
}
}
