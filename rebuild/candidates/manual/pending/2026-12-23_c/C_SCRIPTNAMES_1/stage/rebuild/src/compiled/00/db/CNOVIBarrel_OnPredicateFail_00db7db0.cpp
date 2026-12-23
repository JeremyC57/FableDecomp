// NScript::CQ_NewOakValeIntroScript::CNOVI_Barrel::OnPredicateFail() -- the barrel is broken: set both flags and keep its position
// Leaf: ?OnPredicateFail@CNOVI_Barrel@CQ_NewOakValeIntroScript@NScript@@EAEXXZ
// Name: slot 5 of the entity class table (Ego_r.pdb and FableWin.pdb name sets); the class body is the shared engine/CQ_NewOakValeIntroScript.h (C_SCRIPTNAMES_1).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00DB7DB0, length 64 bytes.
// Shape: `this` in esi, the quest reloaded for each store, the position copied as three dwords, `ret`.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_ENTITIES3
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_NewOakValeIntroScript.h"
#include "engine/CGameScriptInterfaceBase.h"

void NScript::CQ_NewOakValeIntroScript::CNOVI_Barrel::OnPredicateFail()
{
    ParentClass.BarrelBrokenInstantaneous = true;
    ParentClass.BarrelBrokenPersistent = true;
    ParentClass.BarrelBrokenPos = Me.GetPos();
}
