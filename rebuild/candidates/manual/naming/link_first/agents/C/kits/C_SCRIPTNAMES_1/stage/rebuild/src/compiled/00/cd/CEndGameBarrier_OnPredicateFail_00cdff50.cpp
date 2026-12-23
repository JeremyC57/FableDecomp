// NScript::CPersonalScript_GlobalThingsScript::CEndGameBarrier::OnPredicateFail() -- both force fields are still there: remove them, each with its fading effect
// Leaf: ?OnPredicateFail@CEndGameBarrier@CPersonalScript_GlobalThingsScript@NScript@@EAEXXZ
// Name: slot 5 of the entity class table (Ego_r.pdb and FableWin.pdb name sets); the class body is the shared engine/CPersonalScript_GlobalThingsScript.h (C_SCRIPTNAMES_1).
// Retail00CDFF50,317 bytes; PDB CPersonalScript_GlobalThingsScript::CEndGameBarrier layout52.
// Native string pools122D70E empty,12C3470 NEW_RED_FORCEFIELD_IDLE_01_OFF,12C3450 ...02_OFF.
// Actual Thing/Game/string headers. Verified Thing slots6 GetPos,10 GetAngleXY,75 IsAlive;
// Game slots108 RemoveThing,100 CreateEffect. Returned Thing destructor004AA840; strings99EBF0/99EAE0.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPERSONALSCRIPT_GLOBALTHINGSSCRIPT_CENDGAMEBARRIER_VIRTUALS
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CPersonalScript_GlobalThingsScript.h"
#include "engine/CGameScriptInterfaceBase.h"

void NScript::CPersonalScript_GlobalThingsScript::CEndGameBarrier::OnPredicateFail()
{
    if (ForceField1.IsAlive() && ForceField2.IsAlive()) {
        Game->RemoveThing(ForceField1, false, true);
        Game->RemoveThing(ForceField2, false, true);
        Game->CreateEffect("NEW_RED_FORCEFIELD_IDLE_01_OFF", Me.GetPos(), "", Me.GetAngleXY(), false, false);
        Game->CreateEffect("NEW_RED_FORCEFIELD_IDLE_02_OFF", Me.GetPos(), "", Me.GetAngleXY(), false, false);
    }
}
