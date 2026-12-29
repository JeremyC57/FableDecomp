// NScript::CV_BordelloScript::CBordelloLady::Init() -- reset the lady's flags, take her name from the thing's data string, give her information (unless the bordello became a nunnery), make her unkillable, off the combo multiplier and unscreaming, then price her by name (POLLY 50, AMELIA 100, LUCREZIA 200, SOPHIA 1000, HEDWIG 2000)
// Leaf: ?Init@CBordelloLady@CV_BordelloScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E3AC70, 482 bytes, thiscall, plain `ret` (private virtual, entity vtable slot 2).
// Identity (proven): slot 2 (Init) of the CBordelloLady entity vtable 0x012E3AC8 (slot address 0x012E3AD0 holds this row), the
//   vtable the landed NScript::CV_BordelloScript::CBordelloLady::Alloc 0x00E3AB90 stores (site 0x00E3ABC5); Ego_r.pdb
//   ?Init@CBordelloLady@CV_BordelloScript@NScript@@EAEXXZ, and the body writes exactly the Ego_r CBordelloLady members
//   (WalkingDownstairs +0x1c, PartiedAlready +0x1d, HaveTalked +0x1e, GoldRequired +0x20, NoLongerWorking +0x24, Name +0x28).
//   Catalog label "CScriptGameResourceObjectScriptedThingBase_HandlePoliticianDialogue" is wrong.
// Callees: CScriptThing slot 3 GetDataString (Me +8), CCharString::operator= 0x0099EFB0, CCharString(const char*, long)
//   0x0099EBF0 / ~CCharString 0x0099EAE0, CBasicString<char>::Compare 0x00411570 (__fastcall; called by the
//   inline CCharString == const char*); interface slots 360 SetThingHasInformation, 517 EntitySetAsKillable, 526
//   EntitySetAsToAddToComboMultiplierWhenHit, 611 EntitySetOpinionReactionMask. Literals: "OPINION_REACTION_MASK_DONT_SCREAM"
//   0x012E3A74, "" 0x0122D70E, the five names 0x012E3AE4..0x012E3B08.
// Layout: parent CV_BordelloScript BecomeNunnery +0x4d (Ego_r +0x61; quest-script base 0x14 smaller in retail).
#include <string.h>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO
#define FABLE_RETAIL_BEARDY_ORIGINAL_TEXT_COMPARISON_PASS27
#include "fable_string.h"
#include "engine/CCountedPointer.h"
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
class CScriptBase;
class CPersistContext;
// CEntityScriptBase: the retail model from engine/CEntityScriptBase.h (vtable 0x012C3224, 7 slots, 0x14: Game +0x04, Me +0x08).
#include "engine/CEntityScriptBase.h"

#include "engine/CV_BordelloScript.h"
namespace NScript {
void CV_BordelloScript::CBordelloLady::Init()
{
    WalkingDownstairs = false;
    HaveTalked = false;
    PartiedAlready = false;
    NoLongerWorking = false;
    Name = Me.GetDataString();
    if (!ParentClass.BecomeNunnery)
        Game->SetThingHasInformation(Me, true, false, false);
    Game->EntitySetAsKillable(Me, false, false);
    Game->EntitySetAsToAddToComboMultiplierWhenHit(Me, false);
    Game->EntitySetOpinionReactionMask(Me, "OPINION_REACTION_MASK_DONT_SCREAM");
    GoldRequired = 0;
    if (Name == "POLLY")
        GoldRequired = 50;
    if (Name == "AMELIA")
        GoldRequired = 100;
    if (Name == "LUCREZIA")
        GoldRequired = 200;
    if (Name == "SOPHIA")
        GoldRequired = 1000;
    if (Name == "HEDWIG")
        GoldRequired = 2000;
}
}   // namespace NScript
