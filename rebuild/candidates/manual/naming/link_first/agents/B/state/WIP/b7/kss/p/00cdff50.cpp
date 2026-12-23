// NScript::CPersonalScript_GlobalThingsScript::CEndGameBarrier::OnPredicateFail() -- while both force fields live: remove them and play their switch-off effects.
// Leaf: ?OnPredicateFail@CEndGameBarrier@CPersonalScript_GlobalThingsScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CDFF50, 317 bytes, thiscall; slot 5 of the vftable 0x012C3434, which only the constructor 0x00CDFEB0 stores.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: CScriptThing slots 6 GetPos, 10 GetAngleXY, 75 IsAlive; CGameScriptInterfaceBase slots 108 RemoveThing, 100 CreateEffect; ~CScriptThing 0x004AA840;
//   CCharString(const char*, long) 0x0099EBF0, ~CCharString 0x0099EAE0.
// Literals: 0x0122D70E "", 0x012C3470 NEW_RED_FORCEFIELD_IDLE_01_OFF, 0x012C3450 NEW_RED_FORCEFIELD_IDLE_02_OFF.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CPERSONALSCRIPT_GLOBALTHINGSSCRIPT_CENDGAMEBARRIER_ALLOC_INCLASS
#define FABLE_RETAIL_CPERSONALSCRIPT_GLOBALTHINGSSCRIPT_CENDGAMEBARRIER_OVERRIDES
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CPersonalScript_GlobalThingsScript.h"
#include "engine/C3DVector.h"
void NScript::CPersonalScript_GlobalThingsScript::CEndGameBarrier::OnPredicateFail()
{
    if (ForceField1.IsAlive() && ForceField2.IsAlive()) {
        Game->RemoveThing(ForceField1, false, true);
        Game->RemoveThing(ForceField2, false, true);
        Game->CreateEffect("NEW_RED_FORCEFIELD_IDLE_01_OFF", Me.GetPos(), "", Me.GetAngleXY(), false, false);
        Game->CreateEffect("NEW_RED_FORCEFIELD_IDLE_02_OFF", Me.GetPos(), "", Me.GetAngleXY(), false, false);
    }
}
