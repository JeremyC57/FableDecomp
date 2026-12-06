// CThingVillage::CThingVillage() -- CThingPhysical(4) out of line, the inline CThingGameObject layer (vftable 0x01244F7C, PThingStandingOn
//   default-constructed at +0xC0), then CThingVillage's vftable 0x012451BC and CurrentGraphic (CEngineGraphic, +0xD0) zeroed
// Leaf: ??0CThingVillage@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005299C0, length 79 bytes. Callers: 0x0052AC70 CThingVillage::Alloc (tail jump), 0x0083B7F0.
// Agent BEH21 (2026-12-06, PRIORITY beh21; T3 nf374's port, QUEUE line `nf374 0x005296B0`): the local CThing / CThingGameObject /
//   CEngineGraphic / CThingVillage models -> the shared headers. The base call now binds the PDB spelling at 0x005296B0,
//   ??0CThingPhysical@@QAE@K@Z (Ego_r.pdb + FableWin.pdb; that address's self), not ??0CThing@@QAE@J@Z (0x004C9030's ctor).
//   engine/CThingGameObject.h: _CTOR (FableWin ??0CThingGameObject@@QAE@K@Z, inline) + new _OVERRIDES (the 71-slot vftable's owners, so the
//   emitted ??_7CThingGameObject@@6B@ names retail's slots); engine/CThingVillage.h: _CTOR (FableWin ??0CThingVillage@@QAE@XZ, user-declared
//   public per R1_CTOR_FLAGS) + new _OVERRIDES + new _CURRENTGRAPHIC (the Ego_r member type CEngineGraphic with
//   FABLE_RETAIL_CENGINEGRAPHIC_CTOR = FableWin ??0CEngineGraphic@@QAE@XZ: `xor eax,eax` then three dword + two byte stores at +0xD0..+0xDD,
//   after the CThingVillage vptr store); engine/CThing.h _OPERATORDELETE (??3CThing@@KIXPAX@Z, the deleting destructors' delete).
//   This TU also emits ??_GCThingGameObject (0x005298C0, the thin row that includes this file) and ??_GCThingVillage (0x00529A40).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CTHING_DTOR
#define FABLE_RETAIL_CTHING_CLASSTYPE_CTOR
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEHELPER
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEEFFECTS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES
#define FABLE_RETAIL_CTHING_OPERATORDELETE
#define FABLE_RETAIL_CTHINGPHYSICAL_CTOR
#define FABLE_RETAIL_CTHINGGAMEOBJECT_CTOR
#define FABLE_RETAIL_CTHINGVILLAGE_CTOR
#define FABLE_RETAIL_CTHINGVILLAGE_OVERRIDES
#define FABLE_RETAIL_CTHINGVILLAGE_CURRENTGRAPHIC
#define FABLE_RETAIL_CENGINEGRAPHIC_CTOR
#include "fable_string.h"
#include "engine/CThingVillage.h"

CThingVillage::CThingVillage()
    : CThingGameObject(4)
{
}
