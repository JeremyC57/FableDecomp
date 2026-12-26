// Leaf: ??0CCreatureAction_BlowHorn@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z
// CCreatureAction_BlowHorn::CCreatureAction_BlowHorn(CThingCreatureBase&, CThing&) -- base CCreatureActionBase(owner, -1.0, 1.0, the owner's "BLOW_KNOTHOLE_HORN" animation, the owner's "HORN_BLOW" sound pair, 0, 0), PObjectToUse = the horn thing
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00842EC0, length 163 bytes (+ int3 padding), `ret 8`. Vtable 0x0127428C;
// PObjectToUse is a CIntelligentPointer<CThing> (vtable 0x01238C6C) at retail +0xa8 (PDB +0xb4).
// Callees: CCharString(const char*, long) 0x0099EBF0 ("HORN_BLOW" 0x012743B8, "BLOW_KNOTHOLE_HORN" 0x012743A4), the owner's
// virtual slot 89 (+0x164: the sound pair for a name, hidden return pointer), the animation lookup 0x006924B0 (`__fastcall`),
// CCreatureActionBase::CCreatureActionBase 0x00693B30, ~CCharString 0x0099EAE0 (twice), CBaseIntelligentPointer ctor 0x00A01B10,
// SetPItem 0x00A01B90.
// Shape: both literals are implicit CCharString conversion temporaries, built before any argument is pushed in right-to-left
// argument order (the sound name first) and destroyed after the base call in reverse order; the pointer member is constructed
// from the thing in the init list (inline converting ctor: base ctor, derived vtable, SetPItem).
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's 70 slots.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREACTION_BLOWHORN
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_BlowHorn.h"
CCreatureAction_BlowHorn::CCreatureAction_BlowHorn(CThingCreatureBase& owner, CThing& horn)
    : CCreatureActionBase(owner, -1.0f, 1.0f, GetRandomAnimFromName(owner, "BLOW_KNOTHOLE_HORN"), owner.GetSoundPair("HORN_BLOW"), 0, 0)
    , PObjectToUse(&horn)
{
}
