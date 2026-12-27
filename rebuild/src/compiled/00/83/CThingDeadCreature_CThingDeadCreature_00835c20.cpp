// CThingDeadCreature::CThingDeadCreature() -- construct the physical thing as type 13, the game-object layer (its standing-on intelligent pointer) and the dead creature's own members (null animation filter, null killer, no body reorienter, decay not started)
// NF83 (round 7, q11021 / q11022 binder): the local CBaseIntelligentPointer-derived vtable stand-in(s) replaced by the shared
//   engine/CIntelligentPointer.h CIntelligentPointer<CThing> / <CThingCreatureBase> (vtables ??_7?$CIntelligentPointer@VCThing@@@@6B@ 0x01238C6C,
//   ??_7?$CIntelligentPointer@VCThingCreatureBase@@@@6B@ 0x0123E7D8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00835C20, length 94 bytes (+ int3 padding).
// Callees: CThingPhysical::CThingPhysical(long type) @ 0x005296B0 (out of line, called with 13; manifest label
// "CTCDPhysicalObstruction" is propagated), CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 (twice).
// Vtables: CThingGameObject 0x01244F7C, CIntelligentPointer<CThing> 0x01238C6C, CThingDeadCreature 0x01272B04,
// CIntelligentPointer<const CThingCreatureBase> 0x0125AAEC (rtti-vtables.tsv).
// Layout: Ego_r.pdb CThingGameObject (0xe8) puts PThingStandingOn at +0xd8 and its bitfield byte at +0xe0, CThingDeadCreature
// (0x108) PAnimFilter +0xe8, PKiller +0xf0, BodyDieTimer +0xf8, BodyReorienter +0xfc, StartedDecay +0x100; retail is
// 0x18 bytes narrower ahead of them (PThingStandingOn +0xc0, the bitfield byte +0xc8, then +0xd0 / +0xd8 / +0xe0 / +0xe4 /
// +0xe8). Classes: engine/CThingDeadCreature.h over engine/CThingGameObject.h (account C, 2026-12-26; before, a local model).
// Shape: the CThingGameObject constructor is inline (its vtable store right after the base call, then its member
// pointer: base constructor + vtable store); the derived vtable store follows, then the init list in declaration
// order: the counted pointer's two zero words (scheduled before the killer's constructor call), the killer pointer, the
// scoped_ptr (a member object with an inline constructor: its zero store lands before `pop edi`, where a plain pointer
// initialiser sinks below it) and the bool; BodyDieTimer is left uninitialised.
// Leaf: ??0CThingDeadCreature@@QAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CTHING_DTOR
#define FABLE_RETAIL_CTHING_CLASSTYPE_CTOR
#define FABLE_RETAIL_CTHING_OPERATORNEW
#define FABLE_RETAIL_CTHING_OPERATORDELETE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEHELPER
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEEFFECTS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_CTOR
#define FABLE_RETAIL_CTHINGGAMEOBJECT_CTOR
#define FABLE_RETAIL_CTHINGGAMEOBJECT_LEVELSCRIPT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGDEADCREATURE_ANIMATION
#define FABLE_RETAIL_CTHINGDEADCREATURE_KILLER_PASS26
#define FABLE_RETAIL_CTHINGBODYREORIENTER_DTOR_DECL
#define FABLE_RETAIL_CTHINGDEADCREATURE_BODYREORIENTER
#define FABLE_RETAIL_CTHINGDEADCREATURE_CREATEFROMDEF
#define FABLE_RETAIL_CTHINGDEADCREATURE_VSLOTS
#define FABLE_RETAIL_CTHINGDEADCREATURE_OVERRIDES
#define FABLE_RETAIL_CTHINGDEADCREATURE_CTOR_DECL
#include "fable_string.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingDeadCreature.h"

CThingDeadCreature::CThingDeadCreature()
    : CThingGameObject(13)
    , StartedDecay(false)
{
}
