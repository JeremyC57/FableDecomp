// CModeStandBase::`scalar deleting destructor'(unsigned int flags) -- ~CModeStandBase 0x0073D860 (called, not expanded), then free the object when bit 0
//   is set; returns this
// Leaf: ??_GCModeStandBase@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00863110, 30 bytes, thiscall, `ret 4`; slot 0 of vftable 0x01276D8C (RTTI .?AVCModeStandBase@@), its only reference
//   (0x01276D8C). The body tests bit 0 only: the scalar deleting destructor.
// Name: Ego_r.pdb 0x00817850 ??_GCModeStandBase@@UAEPAXI@Z (one PDB, used as proven; FableWin lists the vftable slot's ??_ECModeStandBase@@UAEPAXI@Z, the
//   RTTI-port dtor label, which VC7.1 emits as a weak alias of this ??_G for a class never array-deleted).
// Port + respell (agent BEH50, 2026-12-07, run uSB; queue PRIORITY beh50 0x00863110, landing beh43 slotscreen ??_E CONFLICT): was the made-up free __fastcall
//   ?CModeStandBase_scalar_deleting_destructor@@YIPAXPAUCModeStandBase@@HI@Z on a row-local struct; now the member the compiler emits for the shared header class
//   engine/CModeStandBase.h, calling ??1CModeStandBase@@UAE@XZ (bound to 0x0073D860, witness 0x008C37C0).
//   CModeStandBase is abstract in retail (CTCCreatureModeManager::CModeBase::GetType pure; vftable 0x01276D8C slot 1 = _purecall 0x00BFEA08), so it cannot be
//   copy-constructed itself: the helper copy-constructs a concrete derived mode on the shared headers, NCreatureMode::CModeSummonerSummon (the landed 0x008CC310
//   helper, verbatim), whose implicit copy constructor expands CModeStandBase's (its vtable store), so the object emits ??_7CModeStandBase@@6B@ and this ??_G
//   pick-any. Defines and includes: those of the landed CModeSummonerSummon ??_G row 0x008CC310.
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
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
void ReferenceModeStandBaseVtable(void* where, const NCreatureMode::CModeSummonerSummon& other)
{
    new (where) NCreatureMode::CModeSummonerSummon(other);
}
}
