// NScript::CV_SickChildScript::CWitch::Init() -- start values; the witch goes away unless the script wants her, else she cannot be pushed or killed
// Leaf: ?Init@CWitch@CV_SickChildScript@NScript@@EAEXXZ
// Name: slot 2 of the entity class table (Ego_r.pdb and FableWin.pdb name sets); the class body is the shared engine/CV_SickChildScript.h (C_SCRIPTNAMES_1).
// Retail: Fable.exe @ 0x00EC80C0, 149 bytes (+int3). PDB ?Init@CWitch@CV_SickChildScript@NScript@@EAEXXZ (private virtual).
// Callees (CGameScriptInterface at +4, slot names from rtti-vtables.tsv vtable 0x01260F0C + the manifest):
//   108 RemoveThing(const CScriptThing&, bool, bool) 0x008910D0, 844 SetIsPushableByHero(CScriptThing, bool) 0x008A6DD0
//   (by value), 360 SetThingHasInformation(const CScriptThing&, bool, bool, bool) 0x0088E440, 517 EntitySetAsKillable
//   0x0088EB30, 526 EntitySetAsToAddToComboMultiplierWhenHit 0x0088EBC0.
// Layout = Ego_r.pdb CWitch (36 bytes): CEntityScriptBase {vptr, Game +4, CScriptThing Me +8}, ParentClass +0x14
// (CV_SickChildScript*; the tested byte at +0x6A lies in a PDB padding run, unnamed), PMasterData +0x18,
// IntroDone +0x1C, ThingsForPotionGot +0x20.
// Shape: as the CNOVI_LiveFather::Init model (agent149 0x00DAC390): Me's address formed once (`lea edi,[esi+8]`),
// the interface re-read for every call; the by-value CScriptThing is built in the argument area by its inline copy
// constructor, which here stores both vtables (CBaseClass 0x01231710 then CScriptThing 0x01238C8C) before the
// counted PImp copy (`inc` of the count block).
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
#include "engine/CV_SickChildScript.h"
#include "engine/CGameScriptInterfaceBase.h"

void NScript::CV_SickChildScript::CWitch::Init()
{
    IntroDone = false;
    ThingsForPotionGot = 0;
    if (!ParentClass.MotherIntroDone)
    {
        Game->RemoveThing(Me, false, true);
        return;
    }
    Game->SetIsPushableByHero(Me, false);
    Game->SetThingHasInformation(Me, false, true, false);
    Game->EntitySetAsKillable(Me, false, false);
    Game->EntitySetAsToAddToComboMultiplierWhenHit(Me, false);
}
