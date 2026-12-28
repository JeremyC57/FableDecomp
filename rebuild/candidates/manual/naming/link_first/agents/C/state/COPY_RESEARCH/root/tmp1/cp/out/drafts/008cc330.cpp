// NCreatureMode::CModeSummonerSummon::~CModeSummonerSummon() -- the implicit destructor: free CreatePositions' storage, ~PTarget, ~Filter (its
//   Group string, then the CAnimFilterBase vptr), then tail-jump to ~CModeStandBase 0x0073D860; no own vptr store
// Leaf: ??1CModeSummonerSummon@NCreatureMode@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008CC330, 50 bytes, thiscall, tail `jmp`. Ego_r 0x00903940 + FableWin 0x029F0C10 (both "public virtual
//   compiler-generated"). Called by the deleting destructor 0x008CC310.
// Callees: free 0x00BFEA14 (the vector's deallocate), ~CBaseIntelligentPointer 0x00A01C10, ~CCharString 0x0099EAE0, ~CModeStandBase 0x0073D860.
// Port (agent BEH42, run uMS): was the row-local STLport vector / allocator / CCharString / CAnimFilterBase / CAnimFilterOfGroup / CModeStandBase
//   models; now the compiler-generated destructor of the shared header class engine/NCreatureMode_CModeSummonerSummon.h (R1: the class declares no
//   destructor), self unchanged.
// Port (agent BEH43, run uMS2; landing beh42 ruling 5): the held BEH42 source with the helper changed. Fidelity: scaffolding, not retail: an
//   implicit destructor is a COMDAT VC7.1 emits where it is used; the anonymous-namespace helper below calls it qualified (a direct, non-virtual
//   call), so this object emits ??1 pick-any with exactly retail's callees and no copy-constructor expansion (BEH42's implicit-copy helper also
//   emitted the CModeStandBase / CModeBase / CBaseIntelligentPointer vtables and a NEQ CIntelligentPointer copy). The member CAnimFilterOfGroup's
//   implicit destructor stores the CAnimFilterBase vptr, so ??_7CAnimFilterBase is still emitted (landing beh42 ruling 4's listed debt). Internal
//   to this TU; never called. The CModeStandBase `_ACTIVATE` / `_DEACTIVATE` declarations keep the prelude text equal to 0x008CC310's.
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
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
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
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
void DestroySummonerSummon(NCreatureMode::CModeSummonerSummon* mode)
{
    mode->NCreatureMode::CModeSummonerSummon::~CModeSummonerSummon();
}
}
