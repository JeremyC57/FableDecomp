// CThingDeadCreature::CreateFromDef(const CThingBaseDef& def) -- the dead body takes only its definition's start-kill-locked flag (+0x41 bit 2) as its kill lock (+0x91 bit 6); no base CreateFromDef call
// Leaf: ?CreateFromDef@CThingDeadCreature@@MAEXABVCThingBaseDef@@@Z
// Name: Ego_r.pdb + FableWin.pdb ?CreateFromDef@CThingDeadCreature@@MAEXABVCThingBaseDef@@@Z (protected virtual). Second source, read from
//   Fable.exe: the vftable whose COL names .?AVCThingDeadCreature@@ (0x01272B04) has 0x00835AA0 at slot 15, CThing::CreateFromDef's slot
//   (0x004CA930 in ??_7CThing 0x01239ABC).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00835AA0, 32 bytes, `ret 4`. Callees: none.
// Port (agent BEH19 rsDC, PRIORITY beh19; closes no T3 line): was a local CThingBaseDef / CThingDeadCreature model with descriptive bit
//   names and the public non-virtual QAE self; now engine/CThingDeadCreature.h (new FABLE_RETAIL_CTHINGDEADCREATURE_CREATEFROMDEF) on
//   CThing.h's original vftable model: CThing::KillLocked (+0x91 bit 6) = CThingBaseDef::StartKillLocked (+0x41 bit 2), the same statement
//   as CThing::CreateFromDef 0x004CA930. Shape: `shl dl,4 ; xor dl,al ; and dl,40h ; xor al,dl` (VC's one-bit bitfield merge).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTHINGDEADCREATURE_CREATEFROMDEF
#include "fable_string.h"
#include "engine/CThingDeadCreature.h"
#include "engine/CThingBaseDef.h"

void CThingDeadCreature::CreateFromDef(const CThingBaseDef& def)
{
    KillLocked = def.StartKillLocked;
}
