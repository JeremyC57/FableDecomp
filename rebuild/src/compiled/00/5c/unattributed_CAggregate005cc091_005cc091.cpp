// CCreatureAction_UnsheatheItemFromInventory::~CCreatureAction_UnsheatheItemFromInventory() -- the implicit destructor's own COMDAT: release
// PFollowUpAction (+0xB0) through ReleaseData, destroy PUnsheatheItem (+0xA8), then ~CCreatureActionBase 0x00693EF0 by tail call (no vptr store)
// Leaf: ??1CCreatureAction_UnsheatheItemFromInventory@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005CC091, oracle length 33 bytes (unpadded: a size-optimised TU, the next function at 0x005CC0B2).
//
// Retail bytes:  push esi ; mov esi,ecx ; lea ecx,[esi+0xb0] ; call 0x0048AFB0 ; lea ecx,[esi+0xa8] ; call 0x00A01C10 ; mov ecx,esi ; pop esi ;
//   jmp 0x00693EF0
// Name: Ego_r.pdb 0x0051C4F0 and FableWin.pdb 0x01D8BFA0 ??1CCreatureAction_UnsheatheItemFromInventory@@UAE@XZ; the shared header
//   engine/CCreatureAction_UnsheatheItemFromInventory.h already names 0x005CC091 its destructor. NFB7 (2026-12-08) respelt the made-up
//   ??1CAggregate_005cc091@@QAE@XZ (a local CCreatureActionBase / CBaseIntelligentPointer / CMember_0048afb0 aggregate) to this name.
// Members (Ego_r.pdb, the header): PUnsheatheItem CIntelligentPointer<CThing> +0xA8 (~CBaseIntelligentPointer 0x00A01C10, the landed
//   ??1CBaseIntelligentPointer@@UAE@XZ), PFollowUpAction CCountedPointer<CCreatureActionBase> +0xB0. Its release is the call to 0x0048AFB0, the
//   landed ?ReleaseData@?$CCountedPointer@VCCreatureActionBase@@@@QAEXXZ (FableWin.pdb ReleaseData name; ~CCountedPointer is { ReleaseData(); },
//   expanded here; engine/CCountedPointer.h FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY declares ReleaseData only, so it is called).
// Shape: no vtable store, VC7.1's implicit destructor (the new add-only opt-in FABLE_RETAIL_CCREATUREACTION_UNSHEATHE_IMPLICIT_DTOR leaves out the
//   PDB-generated user declaration; a user-declared one stores the vptr first, GOTCHAS 73), exactly as the sibling ~CCreatureAction_SheatheItemToInventory
//   0x0048C950 (FABLE_RETAIL_CCREATUREACTION_SHEATHEITEMTOINVENTORY_IMPLICIT_DTOR); DestroyOne (a destruction by name, ungraded) makes VC7.1 emit
//   the out-of-line implicit ??1. Defines and includes: the landed includer 0x0069F0F0's set.
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#define FABLE_RETAIL_CANIMATIONENTRY_TRANSITION_CTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_MEMBER
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#define FABLE_RETAIL_CCREATUREACTION_UNSHEATHE_IMPLICIT_DTOR
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CDefPointer.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingPhysical.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CSoundPair.h"
#include "engine/CAnimationEntry.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_UnsheatheItemFromInventory.h"

// Emission helper: destroying the object by name is what makes VC7.1 emit the out-of-line implicit ??1.
void DestroyOne(CCreatureAction_UnsheatheItemFromInventory* object)
{
    object->CCreatureAction_UnsheatheItemFromInventory::~CCreatureAction_UnsheatheItemFromInventory();
}
