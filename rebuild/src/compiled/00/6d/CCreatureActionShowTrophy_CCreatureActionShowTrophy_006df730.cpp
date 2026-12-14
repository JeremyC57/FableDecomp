// CCreatureAction_ShowTrophy::CCreatureAction_ShowTrophy(CThingCreatureBase*, CThing*, const CCharString&, long) -- base CCreatureActionBase(owner, -1.0, 0.95, the owner's animation for the name, zeroed CSoundPair, 100, last), own vtable, the trophy pointer, two cleared fields and a second, empty intelligent pointer
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006DF730, length 143 bytes (+ int3 padding).
// Callees: GetRandomAnimFromName(CThingCreatureBase*, const CCharString&) @ 0x006924B0 (register arguments: ecx owner, edx name; it forwards to
// 0x00662FA0(name, 1); the manifest "CMainGameComponent::BeginInputLoading" label is propagated), CCreatureActionBase::CCreatureActionBase(CThingCreatureBase*,
// float, float, CAnimationEntry*, const CSoundPair&, long, long) @ 0x00693B30, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 (twice),
// CBaseIntelligentPointer::SetPItem @ 0x00A01B90. Own vtable 0x0125F7B4 (rtti-vtables.tsv); the members' CIntelligentPointer vtable 0x01238C6C.
// Shape: `ret 10h`; the base arguments are evaluated right to left (the last parameter, 100, the sound-pair temporary zeroed from ebx, the
// lookup, 0.95f, -1.0f, the owner); ebx = 0 is shared by the sound pair and the two cleared fields. The second intelligent pointer sits at the
// UNALIGNED offset +0xb5 (after the byte at +0xb4): the class is packed to 1 (Ego_r.pdb packs it the same way).
// The PDB header (CCreatureAction_ShowTrophy, 0x0c bytes high) flattens the base, so `this` is modelled locally.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/006df730 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??0CCreatureAction_ShowTrophy@@QAE@AAVCThingCreatureBase@@AAVCThing@@ABVCCharString@@J@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureActionBase.h"
#define FABLE_RETAIL_CCREATUREACTION_SHOWTROPHY_USE
#define FABLE_RETAIL_SHOWTROPHY_IMPLICIT_DTOR_PASS33
#include "engine/CCreatureAction_ShowTrophy.h"

CCreatureAction_ShowTrophy::CCreatureAction_ShowTrophy(CThingCreatureBase& creature,
    CThing& trophy, const CCharString& animation, long priority)
    : CCreatureActionBase(creature, -1.0f, 0.95f, GetRandomAnimFromName(creature, animation),
                          CSoundPair(), 100, priority),
      PTrophyBeingShown(&trophy), ShowingTrophyDeedHandle(0), PostedDeed(false)
{
}
