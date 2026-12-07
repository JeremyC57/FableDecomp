// NCreatureMode::CModeSummonerSummon::`scalar deleting destructor'(unsigned int flags) -- the implicit destructor ??1 0x008CC330 (called, not
//   expanded), then free the object when bit 0 is set; returns this
// Leaf: ??_GCModeSummonerSummon@NCreatureMode@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008CC310, 30 bytes, thiscall, `ret 4`; vftable 0x01282BA0 slot 0 (RTTI .?AVCModeSummonerSummon@NCreatureMode@@),
//   its only reference. Ego_r 0x009039A0 + FableWin 0x029F0BD0.
// Port + respell (agent BEH42, run uMS): was the free __fastcall stand-in ?CModeSummonerSummon_scalar_deleting_destructor@@YIPAXPAUCModeSummonerSummon@@HI@Z
//   on a row-local struct calling the destructor through the made-up ?CModeSummonerSummon_dtor@@YIXPAUCModeSummonerSummon@@@Z; now the member the
//   compiler emits for the shared header class engine/NCreatureMode_CModeSummonerSummon.h, calling the landed ??1CModeSummonerSummon@NCreatureMode@@UAE@XZ
//   (0x008CC330's self). The run's ctor object 0x008CC0B0 emits this ??_G byte-identical (vtgate2 slot 0 bytes EQ).
// Fidelity: scaffolding, not retail (nf86 / nf88 pattern, the 0x009568E0 recipe; uSI 0x008CC410): the deleting destructor is a compiler-emitted
//   COMDAT that VC7.1 emits with the vtable. The class's constructor is out of line (row 0x008CC0B0), so the anonymous-namespace helper below
//   expands the implicit copy constructor instead (its vtable store); this object then emits ??_7 and ??_G pick-any, as the ctor row does (the
//   same prelude text). Internal to this TU; never called.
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
