// NScript::CV_ParanoidWhispersScript::CSecretWhisperingMan::OnPredicateFail() -- the whispering man was killed: the script's angry state, the digging spot shown again, a new objective
// Leaf: ?OnPredicateFail@CSecretWhisperingMan@CV_ParanoidWhispersScript@NScript@@EAEXXZ
// Name: slot 5 of the entity class table (Ego_r.pdb and FableWin.pdb name sets); the class body is the shared engine/CV_ParanoidWhispersScript.h (C_SCRIPTNAMES_1).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EBFC10, 210 bytes (+ int3 padding), `ret`; entity-script vtable slot 3
//   (vtable entry 0x012F1024; the factory 0x00EBFB00 "SecretWhisperingMan" allocates 0x28 = Ego_r.pdb sizeof 40).
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0 (literals "" @ 0x0122D70E, "OakBay" @ 0x012D31E4,
//   "TEXT_QUEST_MAYORS_INVITATION_OBJECTIVE_05" @ 0x012F102C, "V_MayorsInvitation" @ 0x012C5008), ~CCharString @ 0x0099EAE0,
//   CScriptThing slot 18 MsgIsKilledBy(const CCharString&) (+0x48, 0x004AAAF0), CGameScriptInterface slot 296
//   SetQuestCardObjective(4 x const CCharString&) (+0x4A0).
// Shape: the "" conversion temporary lives only for the test (the bool rides in bl across its destructor); the four
//   SetQuestCardObjective literals are implicit conversion temporaries built right to left into the 16-byte frame
//   before the vtable fetch, then destroyed in construction-reverse order. Same TU family as the landed
//   CDarkwoodRockTroll::OnPredicateFail 0x00E03B00 and CTraderToRescue::OnPredicateFail 0x00DFB100.
// Layout = Ego_r.pdb CSecretWhisperingMan (40 bytes): CEntityScriptBase {vptr, Game +4, CScriptThing Me +8},
//   ParentClass +0x14 (CV_ParanoidWhispersScript: ParanoidState +0x48, HideDiggingSpot +0x4C = PDB - 0x14),
//   PMasterData +0x18, StartPos +0x1C.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CV_ParanoidWhispersScript.h"
#include "engine/CGameScriptInterfaceBase.h"

void NScript::CV_ParanoidWhispersScript::CSecretWhisperingMan::OnPredicateFail()
{
    if (Me.MsgIsKilledBy("")) {
        ParentClass.ParanoidState = CV_ParanoidWhispersScript::PS_ANGRY;
        ParentClass.HideDiggingSpot = false;
        Game->SetQuestCardObjective("V_MayorsInvitation", "TEXT_QUEST_MAYORS_INVITATION_OBJECTIVE_05", "OakBay", "");
    }
}
