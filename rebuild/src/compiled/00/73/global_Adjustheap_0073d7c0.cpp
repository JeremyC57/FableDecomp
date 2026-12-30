// void std::__adjust_heap<std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo> *, int, std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo>, CKeyPairCompareLess<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo>>(std::pair<unsigned long, CTCCreatureModeManage
// Leaf: ??$__adjust_heap@PAU?$pair@KVCRegisteredModeInfo@CTCCreatureModeManager@@@std@@HU12@V?$CKeyPairCompareLess@KVCRegisteredModeInfo@CTCCreatureModeManager@@@@@std@@YIXPAU?$pair@KVCRegisteredModeInfo@CTCCreatureModeManager@@@0@HHU10@V?$CKeyPairCompareLess@KVCRegisteredModeInfo@CTCCreatureModeManager@@@@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0073d7c0, 106 bytes.
// Callee: 0x0073D020 _Push_heap (same instantiation).  first arrives in ecx, hole in edx (link-time
// __fastcall); bottom, the pair by value (8 bytes, built in its argument slot by the user copy
// constructor: `sub esp,8 ; mov eax,esp`) and the empty comparator (4-byte slot) follow (`ret 10h`).
// Shape: VC7.1 <algorithm> `_Adjust_heap`: idx = 2*idx+2, step to the left child when
// pred(right, left), take the lone child at the bottom, push the saved value back up.  The compare
// is an UNSIGNED `cmp ; jae` (key < key) over an 8-byte element: a (unsigned long key, dword value)
// pair.  The propagated label pair<unsigned long, NParticleEngine::CParticleUpdateParamDesc<..>>
// cannot be right as written: the PDB gives CParticleUpdateParamDesc<ulong,ulong> 12 bytes, which
// would make a 16-byte element; the 8-byte stride says the second member is a single dword.
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_ADJUST_HEAP_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_REGISTRY
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CTCCreatureModeManager.h"

typedef std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo> TModePair;
template void __fastcall std::__adjust_heap(std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo>*, int, int, std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo>, CKeyPairCompareLess<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo>);
