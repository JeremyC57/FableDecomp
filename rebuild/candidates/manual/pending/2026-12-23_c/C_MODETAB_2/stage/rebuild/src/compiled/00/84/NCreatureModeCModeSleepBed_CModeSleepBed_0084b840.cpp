// NCreatureMode::CModeSleepBed::~CModeSleepBed() -- release PRemoveAction, destroy SleepAnimName and the filter, then the inlined CModeBase destructor
// Leaf: ??1CModeSleepBed@NCreatureMode@@UAE@XZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pBlock->Info are the header CCountedPointer's (same offsets); the local SCountBlock (= CCPPointerInfo) members m_references->RefCount, m_pItem->DeleteFunc are the header CCPPointerInfo's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0084B840, 98 bytes (`ret`).
// Label: the catalog's "CModeIntangible::~CModeIntangible" is a byte-twin propagation; the offsets (counted pointer
// +0x2c/+0x30, string +0x28, filter +0x1c with its string at +0x20) are CModeSleepBed's (Ego_r.pdb; constructors
// 0x0084B7C0 / 0x008D7CD0).
// Callees: operator delete @ 0x00BFE9BC (the count block), ~CCharString @ 0x0099EAE0 (three strings).
// Vtables stored: 0x0122FFCC (CAnimFilterBase, the filters at +0x1c and +8), 0x012673CC (CModeBase) -- never the
// derived 0x01275760.
// Shape: the counted pointer's inline destructor (re-read the block after the decrement, destroy through the
// block's pointer-to-member, delete the block, clear both words); filters destroyed through the implicit
// CAnimFilterOfGroup destructor (string, then the base's vtable store); the class is `__declspec(novtable)` in this TU, so the most
// derived vtable is never re-stored.
// Class (account C, 2026-12-24): the shared engine/NCreatureMode_CModeSleepBed.h with the implicit destructor in place of the local copy with a written one and `__declspec(novtable)`: retail stores no table of the class itself, as an implicit destructor does.
//   The base's table 0x012673CC has its 12 slots (it had one).
#define FABLE_RETAIL_CMODEBASE_CTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_DRAGONBASE_LIFETIME_PASS29
#define FABLE_RETAIL_CMODEBASE_INLINE_DTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/NCreatureMode_CModeSleepBed.h"
namespace {
// Not part of the function: this use makes VC7.1 emit the implicit destructor (as in 0x0073EAC0).
void ReferenceDestructor(NCreatureMode::CModeSleepBed* mode)
{
    mode->NCreatureMode::CModeSleepBed::~CModeSleepBed();
}
}
