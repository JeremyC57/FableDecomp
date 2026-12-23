// Leaf: ??0CModeBase@CTCCreatureModeManager@@QAE@AAVCThing@@@Z
// CModeBase::CModeBase(CThing&) -- creature-mode base ctor: vtable, parent thing, weapon-based CAnimFilterOfGroup, frame countdown -1, inactive
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0073EAC0, 124 bytes.
// Shape: the vtable (0x012673CC) is stored, the parent thing goes to +4 (scheduled between the
// literal pushes and the CCharString ctor call), then the CAnimFilterOfGroup WeaponBasedFilter at +8
// (vtable 0x01267568) is built from an implicit CCharString conversion temporary of the literal
// @ 0x012674DC: inline ctor = default string (0x0099E4B0), assign (0x0099EFB0), CRC (0x004014A0,
// __fastcall seed/data/length, empty literal 0x0129AAF4 for a null block). The temporary dies
// (0x0099EAE0) [CRC arguments via the GetPString/GetLength ternary accessors; the merged if/else
// form flips the register choice] before FramesBeforeRemovingSelf (+0x14) = -1 and Active (+0x18) = false: plain
// initialisers in declaration order. Members named after the PDB fields listed in the landed
// CModeSleepBed ctor (0x0084B7C0).
// Shared headers (editor ED2, 2026-12-23): CModeBase, CCharString and CAnimFilterOfGroup from engine/, with the slots of the vtables; were local classes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#define FABLE_RETAIL_CMODEBASE_CTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_INLINE_DTOR
#define FABLE_RETAIL_DRAGONBASE_LIFETIME_PASS29
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"

CTCCreatureModeManager::CModeBase::CModeBase(CThing& parent_thing)
    : ParentThing(parent_thing)
    , WeaponBasedFilter("STAND")          // literal @ 0x012674DC (masked)
    , FramesBeforeRemovingSelf(-1)
    , Active(false)
{
}

namespace {
// Fidelity: scaffolding, not retail: refers to the inline destructor (retail copy 0x00739E20). With it in the object VC7.1 expands the
// members' destructors in the scalar deleting destructor 0x00739EE0 as retail does. Never called, internal to this object.
void ReferenceModeBaseDestructor(CTCCreatureModeManager::CModeBase* mode)
{
    mode->CTCCreatureModeManager::CModeBase::~CModeBase();
}
}
