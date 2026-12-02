// CTCCombat::IsAbleToBeKnockedDown() const -- whether the parent creature's combat type def allows a knock-down (CanBeKnockedDown)
// Leaf: ?IsAbleToBeKnockedDown@CTCCombat@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007331A0, 20 bytes, thiscall:
//   `mov ecx,[ecx+24h] ; call GetCombatTypeDef ; mov cl,[eax+9Ch] ; test cl,cl ; setne al ; ret`.
// Names (wfn4 F-N2-10; was the free stand-in ?CTCCombat_IsAbleToBeKnockedDown@@YIDPAD@Z calling ?GetSub@@YIPAVCThingCreatureBase@@PAVCTCCombat@@@Z
//   on a row-local 0x9D-byte view): Ego_r.pdb + FableWin.pdb ?IsAbleToBeKnockedDown@CTCCombat@@QBE_NXZ (declared by engine/CTCCombat.h; the
//   landed caller 0x00667D30 OnHit binds it); callee Ego_r ?GetCombatTypeDef@CThingCreatureBase@@QBEABVCCombatTypeDef@@XZ 0x00666D10.
//   Layout: CTCCombat::ParentCreature +0x24, CCombatTypeDef::CanBeKnockedDown +0x9C (engine headers).
// Shape: the `? true : false` gives retail's `mov cl,[eax+9Ch] ; test cl,cl ; setne al` (a plain bool return is `mov al`, 15 bytes;
//   `!= false` / `!!` widen through ecx, 24 bytes).
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_GETCOMBATTYPEDEF
#define FABLE_RETAIL_CCOMBATABILITY
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_CCOMBATTYPEDEF
#include "fable_string.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCCombat.h"
#include "engine/CCombatTypeDef.h"
bool CTCCombat::IsAbleToBeKnockedDown() const
{
    return ParentCreature->GetCombatTypeDef().CanBeKnockedDown ? true : false;
}
