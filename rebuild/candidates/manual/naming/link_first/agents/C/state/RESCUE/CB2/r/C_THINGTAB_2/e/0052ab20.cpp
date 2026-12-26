// CThingPlayerCreature::CThingPlayerCreature() -- player creature: CThingCreatureBase(2) base, vtable, the relative-movement acceleration map built empty, the two def pointers cleared
// Leaf: ??0CThingPlayerCreature@@QAE@XZ
// Retail: Fable.exe @ 0x0052AB20, 93 bytes (16-aligned /O2 entry), thiscall `ret`, returns this.
// Identity: the stored vtable 0x012457FC is RTTI .?AVCThingPlayerCreature@@ (base CThingCreatureBase); PDB name set
// `??0CThingPlayerCreature@@QAE@XZ`; callers the thing factory thunk 0x0052B892 (`jmp`) and 0x006AC933. The catalog
// label C3DMeshFileBoneChunk::C3DMeshFileBoneChunk is propagated.
// Callees: CThingCreatureBase::CThingCreatureBase(unsigned long) 0x00666090 (bound `??0CThingCreatureBase@@QAE@K@Z`) with 2;
// malloc 0x00BFEA0E (the 0x24-byte _Rb_tree header node: base 0x10 + pair<const EGameAction, pair<C3DVector,long> > 0x14).
// Layout: Ego_r.pdb CThingPlayerCreature, retail = Ego_r - 0x28 (the base's containers) and a further -4 after the map:
// RelativeMovementAccelerationComponents +0x1A8, PHeroCombatDef +0x1E8, PPlayerMovementDef +0x1EC (C3DVector is packed).
// Shape: STLport 4.6 map() inlined: _Rb_tree_base(a): _M_header(a, 0), header = allocate(1); then _M_node_count(0) and
// _M_empty_initialize (color red = 0, root 0, leftmost = rightmost = header; each store reloads the header after the byte
// store). The C3DVector members have empty default constructors.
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
#define FABLE_RETAIL_CTHINGBODYREORIENTER_DTOR_DECL
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ONDIE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ONKILL
#define FABLE_RETAIL_CTHINGCREATUREBASE_SAVE
#define FABLE_RETAIL_CTHINGCREATUREBASE_WORLDUPDATE
#define FABLE_RETAIL_CTHINGCREATUREBASE_LEVELSCRIPT
#define FABLE_RETAIL_CTHINGCREATUREBASE_CONSTRUCT
#define FABLE_RETAIL_CTHINGCREATUREBASE_ONCOLLISION
#define FABLE_RETAIL_CREATURE_ONCREATE_PASS27
#define FABLE_RETAIL_CTHINGCREATUREBASE_TYPED_MEMBERS
#define FABLE_RETAIL_CTHINGCREATUREBASE_OVERRIDES
#define FABLE_RETAIL_CTHINGCREATUREBASE_CTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE_ACCELERATIONMAP
#define FABLE_RETAIL_CTHINGPLAYERCREATURE_ONDIE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE_PREONKILL
#define FABLE_RETAIL_CTHINGPLAYERCREATURE_ONHIT_PASS26
#define FABLE_RETAIL_CTHINGPLAYERCREATURE_ONCOLLISION
#define FABLE_RETAIL_CTHINGPLAYERCREATURE_WORLDUPDATE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE_WORLDUPDATEBULLETTIME
#define FABLE_RETAIL_CTHINGPLAYERCREATURE_OVERRIDES
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/EMovementType.h"
enum EGameAction;
#include "engine/CThingPlayerCreature.h"

CThingPlayerCreature::CThingPlayerCreature()
    : CThingCreatureBase(2)
{
}