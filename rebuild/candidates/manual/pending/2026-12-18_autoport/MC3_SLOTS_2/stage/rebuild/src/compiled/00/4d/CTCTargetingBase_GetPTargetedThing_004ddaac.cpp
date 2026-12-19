// CTCTargetingBase::GetPTargetedThing() const -- the thing the intelligent pointer PTargetedThing holds
// Leaf: ?GetPTargetedThing@CTCTargetingBase@@UBEPAVCThing@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DDAAC, 8 bytes `add ecx,25h ; jmp CBaseIntelligentPointer::GetPItem 0x00A01B50`, thiscall; no
// direct callers (CTCTargetingPlayer::GetPTargetedThing 0x00802610 reaches it as a qualified base call through its own body).
// Identity: slot 33 of CTCTargetingBase's vtable 0x01271E74 (and CTCTargetingAI 0x012411FC, CTCTargetingSpirit 0x012419A4; CTCTargetingPlayer
// 0x0124280C overrides slot 33 with 0x00802610): the header's virtual order after CTCBase's 28 (28 GetPBestThingForMeleeAttack 0x004DDA83,
// 30 GetPBestThingForProjectileTargetingLock 0x004DDA86, 33 GetPTargetedThing, 34 SetPTargetedThing 0x004DDAB4, 35 GetPProjectileTargetedThing
// 0x004DDA89, all landed); Ego_r.pdb + FableWin.pdb ?GetPTargetedThing@CTCTargetingBase@@UBEPAVCThing@@XZ. PTargetedThing at +0x25 (the
// packed bool + intelligent pointers of engine/CTCTargetingBase.h).
// Pick-any: retail inlines this body into 0x00802610 (`lea ecx,[esi+25h] ; jmp GetPItem`), so it is inline in the class and 0x004DDAAC is its
// COMDAT copy; the landed 0x00802610 emits the same pick-any copy (byte-and-reloc identical). Header opt-in
// FABLE_RETAIL_CTCTARGETINGBASE_GETPTARGETEDTHING_INLINE (the in-class body); the nf86 / nf88 helper below makes this object emit it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCTARGETINGBASE_GETPTARGETEDTHING_INLINE
#include "engine/CIntelligentPointer.h"
#include "engine/C3DVector.h"
#include "engine/CTCBase.h"
#include "engine/CTCTargetingBase.h"

#pragma inline_depth(0)
namespace {
// Fidelity: scaffolding, not retail: a qualified (non-virtual) call of the header's inline GetPTargetedThing with inlining off, so this object
// emits it out of line as a pick-any COMDAT (retail's 0x004DDAAC, vtable 0x01271E74 slot 33). Internal to this TU; never called.
CThing* ReferenceGetPTargetedThing(const CTCTargetingBase& targeting)
{
    return targeting.CTCTargetingBase::GetPTargetedThing();
}
}
