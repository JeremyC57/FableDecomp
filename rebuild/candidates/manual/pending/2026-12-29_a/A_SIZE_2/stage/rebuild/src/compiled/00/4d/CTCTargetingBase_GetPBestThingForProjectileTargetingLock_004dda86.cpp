// CTCTargetingBase::GetPBestThingForProjectileTargetingLock() const -- returns 0
// Leaf: ?GetPBestThingForProjectileTargetingLock@CTCTargetingBase@@UBEPAVCThing@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DDA86, thiscall, `ret`.
// Identity: slot 30 of CTCTargetingBase's vtable 0x01271E74 (defined here: the slot holds this body in 2 vtable(s), all of CTCTargetingBase or derived); the Xbox 360 Test PDB virtual order (third source) aligned on 17 TLC-named slots of that vtable puts GetPBestThingForProjectileTargetingLock(void) at this slot; Ego_r/FableWin name set: ?GetPBestThingForProjectileTargetingLock@CTCTargetingBase@@UBEPAVCThing@@XZ; `ret` matches the signature.
// Header: engine/CTCTargetingBase.h (opt-ins as in the landed row CTCSpecialAbilities_SetupDrainLifeSpell_0072b260.cpp).
// Size mode: 0x004DDA86 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_PLAYER
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CPlayer.h"
CThing* CTCTargetingBase::GetPBestThingForProjectileTargetingLock() const
{
    return 0;
}
