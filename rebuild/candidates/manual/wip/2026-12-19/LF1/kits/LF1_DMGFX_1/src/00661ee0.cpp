// CThingCreatureBase::GetDamageEffect() const -- the creature def's DamageEffectDef.
// Leaf: ?GetDamageEffect@CThingCreatureBase@@QBEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00661EE0, 13 bytes: `mov eax,[ecx+0E0h] ; mov eax,[eax+0F8h] ; ret` (PDef->DamageEffectDef).
// Name evidence: Ego_r.pdb 0x0053CD30 + FableWin.pdb 0x01D8EC30 (debug\thing_creature_base.obj) ?GetDamageEffect@CThingCreatureBase@@QBEKXZ;
//   CThingCreatureDef::DamageEffectDef is +0xF8 (PDB +256 with Ego_r's wider members). engine/CThingCreatureBase.h declares it
//   (FABLE_RETAIL_CTHINGCREATUREBASE_GETDAMAGEEFFECT). Was the stand-in `CountReferences` (a made-up global view).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_GETDAMAGEEFFECT
#define FABLE_RETAIL_CTHINGCREATUREDEF_TRANSFER_PASS24
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingCreatureDef.h"
unsigned long CThingCreatureBase::GetDamageEffect() const
{
    return PDef->DamageEffectDef;
}
