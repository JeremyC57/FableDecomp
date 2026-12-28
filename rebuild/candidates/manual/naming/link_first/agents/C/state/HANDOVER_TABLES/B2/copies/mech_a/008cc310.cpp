// NCreatureMode::CModeSummonerSummon::`scalar deleting destructor'(unsigned int flags) -- the implicit destructor ??1 0x008CC330 (called, not
//   expanded), then free the object when bit 0 is set; returns this
// Leaf: ??_GCModeSummonerSummon@NCreatureMode@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008CC310, 30 bytes, thiscall, `ret 4`; vftable 0x01282BA0 slot 0 (RTTI .?AVCModeSummonerSummon@NCreatureMode@@),
//   its only reference. Ego_r 0x009039A0 + FableWin 0x029F0BD0.
// Port + respell (agent BEH42, run uMS): was the free __fastcall stand-in ?CModeSummonerSummon_scalar_deleting_destructor@@YIPAXPAUCModeSummonerSummon@@HI@Z
//   on a row-local struct calling the destructor through the made-up ?CModeSummonerSummon_dtor@@YIXPAUCModeSummonerSummon@@@Z; now the member the
//   compiler emits for the shared header class engine/NCreatureMode_CModeSummonerSummon.h, calling the landed ??1CModeSummonerSummon@NCreatureMode@@UAE@XZ
//   (0x008CC330's self). The run's ctor object 0x008CC0B0 emits this ??_G byte-identical (vtgate2 slot 0 bytes EQ).
// Port (agent BEH43, run uMS2; landing beh42 ruling 5): the held BEH42 source plus three declaration-side opt-ins, so the implicit copy
//   constructor the helper expands no longer drags made-up or NEQ copies: CModeStandBase `_ACTIVATE` / `_DEACTIVATE` (its vtable slots 5 / 6
//   now name ?OnActivate@CModeStandBase@@UAEXXZ / ?OnDeactivate@CModeStandBase@@UAEXXZ, 0x008621A0 / 0x00861D00's Leafs, not the CModeBase
//   slots) and CIntelligentPointer `_COPY` (the copy through GetPItem / SetPItem, as retail's four out-of-line copies; pk EQ, where the implicit
//   member-wise copy was NEQ x4). Needs runs/uAU and runs/uAF landed first (CModeBase slot 2, CAnimFilterOfGroup slots 0 / 1).
// Fidelity: scaffolding, not retail (nf86 / nf88 pattern, the 0x009568E0 recipe; uSI 0x008CC410): the deleting destructor is a compiler-emitted
//   COMDAT that VC7.1 emits with the vtable. The class's constructor is out of line (row 0x008CC0B0), so the anonymous-namespace helper below
//   expands the implicit copy constructor instead (its vtable store); this object then emits ??_7 and ??_G pick-any, as the ctor row does.
//   Internal to this TU; never called.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_INLINE_DTOR
#define FABLE_RETAIL_DRAGONBASE_LIFETIME_PASS29
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27   // 0x0041CCE4 as in Fable.exe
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
