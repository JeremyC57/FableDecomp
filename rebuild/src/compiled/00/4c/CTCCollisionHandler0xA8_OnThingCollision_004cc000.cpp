// CTCBattleCharge::SetThingCollisionPtr(CThing* thing) -- points CollidedThing (+0x24) at the thing (`CollidedThing = thing;`)
// Leaf: ?SetThingCollisionPtr@CTCBattleCharge@@QAEXPAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004CC000, length 71 bytes, `ret 4`.
// Agent BEH16 (2026-12-06) port + name respell (was the made-up CClass_004cc000::AssignTarget_004cc000(CBaseObject*), bound by
//   its caller as the made-up CTCCollisionHandler_0xA8::OnThingCollision): FableWin.pdb
//   ?SetThingCollisionPtr@CTCBattleCharge@@QAEXPAVCThing@@@Z (0x01CF94A0; one PDB set), right after
//   ?SetThingCollisionPtr@CTCAssassinRush@@QAEXPAVCThing@@@Z (FableWin 0x01CF9410 / Ego_r 0x004CDCD0; retail 0x004CBFB0, the landed
//   sibling: the same body behind its StartTrailDelay test). Evidence: (1) the only caller, CThing::OnCollision 0x004C8DA0
//   (call 0x004C8E21), calls it on the interface-0xA8 component = TCI_BATTLE_CHARGE 168 (engine/ETCInterfaceType.h), as it calls
//   the AssassinRush one on 0xA9 = TCI_ASSASSIN_RUSH (FableWin lists ??$GetTC@VCTCBattleCharge@@@CThing@@ beside
//   GetTC<CTCAssassinRush>); (2) retail 0x004CC000 directly follows 0x004CBFB0; (3) Ego_r.pdb CTCBattleCharge +0x24 (36) is
//   `CIntelligentPointer<CThing> CollidedThing`, the store target here (`lea ecx,[esi+24h]`).
// Shape: the converting CIntelligentPointer<CThing>(T*) temporary (inline base ctor 0x00A01B10, vtable 0x01238C6C
//   ??_7?$CIntelligentPointer@VCThing@@@@6B@, SetPItem 0x00A01B90), the inline operator= (GetPItem 0x00A01B50 on the source,
//   SetPItem on the member: engine/CIntelligentPointer.h _ASSIGN_DIRECT), then the base dtor 0x00A01C10. engine/CIntelligentPointer.h
//   replaces the old local stand-ins (whose vftable spelled ??_7CIntelligentPointer@@6B@, a name bound to 18 tables).
// CTCBattleCharge is engine/CTCBattleCharge.h (agent BEH17): the add-only FABLE_RETAIL_CTCBATTLECHARGE_SETTHINGCOLLISIONPTR opt-in
//   declares SetThingCollisionPtr; CollidedThing +0x24 is the header's _STARTUP_PASS24 + _CREATEHIT_PASS27 member (Ego_r.pdb +36).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBATTLECHARGE_STARTUP_PASS24
#define FABLE_RETAIL_CTCBATTLECHARGE_CREATEHIT_PASS27
#define FABLE_RETAIL_CTCBATTLECHARGE_SETTHINGCOLLISIONPTR
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCBattleCharge.h"

void CTCBattleCharge::SetThingCollisionPtr(CThing* thing)
{
    CollidedThing = thing;
}
