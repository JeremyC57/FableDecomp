// CTCTargetingPlayer::GetPBestThingForProjectileTargetingLock() const -- the player's projectile lock goes on the currently targeted thing
// Leaf: ?GetPBestThingForProjectileTargetingLock@CTCTargetingPlayer@@UBEPAVCThing@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00802640, 8 bytes `add ecx,25h ; jmp CBaseIntelligentPointer::GetPItem 0x00A01B50` (+ int3 padding),
// thiscall; no direct callers.
// Identity: slot 30 of CTCTargetingPlayer's vtable 0x0124280C (CTCTargetingBase slot 30 GetPBestThingForProjectileTargetingLock, base body
// 0x004DDA86 landed); Ego_r.pdb + FableWin.pdb ?GetPBestThingForProjectileTargetingLock@CTCTargetingPlayer@@UBEPAVCThing@@XZ; slot 28
// (0x008031E0) and slot 33 (0x00802610) of the same vtable are the landed CTCTargetingPlayer overrides of the same PDB list.
// Reads CTCTargetingBase::PTargetedThing (+0x25); header opt-in FABLE_RETAIL_CTCTARGETINGPLAYER_PROJECTILELOCK.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCTARGETINGPLAYER
#define FABLE_RETAIL_CTCTARGETINGPLAYER_PROJECTILELOCK
#include "engine/CIntelligentPointer.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCBase.h"
#include "engine/CThing.h"
#include "engine/CTCTargetingPlayer.h"
CThing* CTCTargetingPlayer::GetPBestThingForProjectileTargetingLock() const
{
    return (CThing*)reinterpret_cast<const CBaseIntelligentPointer*>(&PTargetedThing)->GetPItem();
}
