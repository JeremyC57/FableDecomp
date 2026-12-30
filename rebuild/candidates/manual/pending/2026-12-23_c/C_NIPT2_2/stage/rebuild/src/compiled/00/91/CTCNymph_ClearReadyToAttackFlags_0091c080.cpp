// CTCNymph::ClearReadyToAttackFlags() -- clear CanAttack and ReadyToAttack, then drop the target PTarget (+0x68)
// Leaf: ?ClearReadyToAttackFlags@CTCNymph@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0091C080, length 74 bytes (+ int3 padding).
// Form: an inline member, tc_nymph.hpp line 71 (line records of FableWin.pdb).
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10, SetPItem @ 0x00A01B90, GetPItem
// @ 0x00A01B50, ~CBaseIntelligentPointer @ 0x00A01C10 -- all on the 8-byte frame temporary (vtable 0x0123E7D8).
//
// Shape: the two byte flags at +0x58 / +0x59 are cleared first (scheduled between the temporary's address
// formation and its constructor call), then `PTarget = 0` goes through a converting CIntelligentPointer<CThingCreatureBase>
// temporary (base constructor, vtable store, SetPItem(0)), the inline `SetPItem(other.GetPItem())` assignment
// and the temporary's destructor.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_NYMPH_ATTACK_PASS27
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#define FABLE_SIZE_DELETING_DTOR_ITEM CThingCreatureBase
#include "engine/CIntelligentPointer_SizeDeletingDtor.h"   // the deleting destructor 0x004D6915 is size-mode code
#include "engine/CTCNymph.h"

inline void CTCNymph::ClearReadyToAttackFlags()
{
    CanAttack = false;
    ReadyToAttack = false;
    PTarget = 0;
}

namespace {
// Fidelity: scaffolding, not retail: takes the address of the inline member so that this object holds its copy (pick-any). Internal to this file, never called.
void (CTCNymph::* ReferenceClearReadyToAttackFlags())()
{
    return &CTCNymph::ClearReadyToAttackFlags;
}
}
