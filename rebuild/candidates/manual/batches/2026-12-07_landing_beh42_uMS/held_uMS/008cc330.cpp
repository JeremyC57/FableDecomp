// NCreatureMode::CModeSummonerSummon::~CModeSummonerSummon() -- the implicit destructor: free CreatePositions' storage, ~PTarget, ~Filter (its
//   Group string, then the CAnimFilterBase vptr), then tail-jump to ~CModeStandBase 0x0073D860; no own vptr store
// Leaf: ??1CModeSummonerSummon@NCreatureMode@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008CC330, 50 bytes, thiscall, tail `jmp`. Ego_r 0x00903940 + FableWin 0x029F0C10 (both "public virtual
//   compiler-generated"). Called by the deleting destructor 0x008CC310.
// Callees: free 0x00BFEA14 (the vector's deallocate), ~CBaseIntelligentPointer 0x00A01C10, ~CCharString 0x0099EAE0, ~CModeStandBase 0x0073D860.
// Port (agent BEH42, run uMS): was the row-local STLport vector / allocator / CCharString / CAnimFilterBase / CAnimFilterOfGroup / CModeStandBase
//   models; now the compiler-generated destructor of the shared header class engine/NCreatureMode_CModeSummonerSummon.h (R1: the class declares no
//   destructor), self unchanged.
// Fidelity: scaffolding, not retail (the ??_G recipe, as 0x008CC310): an implicit destructor is a COMDAT VC7.1 emits with the vtable; the class's
//   constructor is out of line (row 0x008CC0B0), so the anonymous-namespace helper below expands the implicit copy constructor (its vtable store);
//   this object then emits ??_7, ??_G and this ??1 pick-any, as the ctor and ??_G rows do (the same prelude text). Internal to this TU; never called.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/CModeStandBase.h"
#include "engine/NCreatureMode_CModeSummonerSummon.h"
#include <new>

namespace {
void ReferenceSummonerSummonVtable(void* where, const NCreatureMode::CModeSummonerSummon& other)
{
    new (where) NCreatureMode::CModeSummonerSummon(other);
}
}
