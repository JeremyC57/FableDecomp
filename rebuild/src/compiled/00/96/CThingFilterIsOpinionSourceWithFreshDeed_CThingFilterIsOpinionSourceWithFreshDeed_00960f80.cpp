// Leaf: ??0CThingFilter_IsOpinionSourceWithFreshDeed@@QAE@PAVCThingAICreature@@J_K@Z
// CThingFilter_IsOpinionSourceWithFreshDeed::CThingFilter_IsOpinionSourceWithFreshDeed(CThingAICreature*, long lastVDeedID, unsigned __int64 lastSourceUID) -- constructor: PCreature (CIntelligentPointer at +0) from the pointer, LastVDeedID +8, LastSourceUID +0x10 (two dwords)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00960F80, length 64 bytes.
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, CBaseIntelligentPointer::SetPItem @ 0x00A01B90.
// The manifest label (CActiveDialogueInfo) is propagated: the layout written (intelligent pointer
// at +0, a long at +8, an 8-byte value at +0x10 with +0xc untouched padding, ret 0x10 = pointer +
// long + 64-bit value) is the PDB's CThingFilter_IsOpinionSourceWithFreshDeed {PCreature,
// LastVDeedID, LastSourceUID}. The vtable stored at +0 (0x0123E7E0) is CIntelligentPointer's own
// (a member; the filter object itself is not polymorphic). The 64-bit argument's halves are stored
// from two registers.
#include <new>
class CBaseObject;
class CThingAICreature;
#define FABLE_RETAIL_CTHINGFILTER_ISOPINIONSOURCEWITHFRESHDEED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CINTELLIGENTPOINTER_POINTEE_OPAQUE
#include "engine/CIntelligentPointer.h"
// Written in the class body, in ai_state_group_deed_reaction_root.cpp (FableWin.pdb: line 52; it stands in the object behind
// IsRunnable, lines 83-181, so it was written on demand), and therefore a pick-any function.
#include "engine/CThingFilter_IsOpinionSourceWithFreshDeed.h"

// Fidelity: scaffolding, not retail. The unused helper makes the compiler write the inline constructor.
namespace {
void Construct(void* place, CThingAICreature* creature, long last_vdeed_id, unsigned __int64 last_source_uid)
{
    new (place) CThingFilter_IsOpinionSourceWithFreshDeed(creature, last_vdeed_id, last_source_uid);
}
}
