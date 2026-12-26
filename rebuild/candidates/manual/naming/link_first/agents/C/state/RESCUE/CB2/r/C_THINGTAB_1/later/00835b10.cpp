// CThingDeadCreature::~CThingDeadCreature() -- dead-creature thing dtor: empty user body, then the member dtors in reverse order (delete the body reorienter, release the killer intelligent pointer, release the anim-filter counted pointer) and the tail jump to ~CThingGameObject
// Leaf: ??1CThingDeadCreature@@UAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00835B10, 120 bytes, tail jump to the base destructor.
// Identity: the one vptr store 0x01272B04 carries RTTI `.?AVCThingDeadCreature@@`; Ego_r.pdb has
//   `??1CThingDeadCreature@@UAE@XZ` (virtual). The catalog label is right.
// Callees: CThingBodyReorienter::~CThingBodyReorienter 0x00863790 (Ego_r.pdb `??1CThingBodyReorienter@@QAE@XZ`, non-virtual,
//   so boost::checked_delete calls it directly; the manifest label "Catch@0047e8cc" is wrong), operator delete 0x00BFE9BC
//   (twice: the reorienter and the counted pointer's info block), CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10
//   (PKiller: CIntelligentPointer<T> has no destructor of its own in either PDB, so its implicit one only calls the base),
//   CThingGameObject::~CThingGameObject 0x00838A00 (Ego_r.pdb `??1CThingGameObject@@UAE@XZ`, tail jump); the info block's
//   DeleteFunc is a __fastcall pointer (`mov ecx,[info+8] ; call [info+4]`).
// Layout: Ego_r.pdb CThingDeadCreature (0x108) PAnimFilter +0xe8, PKiller +0xf0, BodyDieTimer +0xf8, BodyReorienter +0xfc,
//   StartedDecay +0x100; retail is 0x18 narrower (STLport containers in the bases): +0xd0 / +0xd8 / +0xe0 / +0xe4 / +0xe8, as
//   the landed ctor 0x00835C20 has it. engine/CThingGameObject.h models the vptr as a data member, so a local polymorphic
//   model of the 0xd0-byte base is used (NOTES.md Header debt).
// Shape: boost::scoped_ptr's dtor is `checked_delete(ptr)` (a null-tested direct dtor call + operator delete); CCountedPointer's
//   inline release (`ReleaseData(); Data = 0; Info = 0;`) re-reads Info after each step, as in the landed CTCLook 0x00753290.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CTHING_DTOR
#define FABLE_RETAIL_CTHING_CLASSTYPE_CTOR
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
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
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

CThingDeadCreature::~CThingDeadCreature()
{
}
