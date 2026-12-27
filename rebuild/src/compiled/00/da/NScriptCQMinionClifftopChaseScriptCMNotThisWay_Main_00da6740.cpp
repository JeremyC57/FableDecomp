// NScript::CQ_MinionClifftopChaseScript::CM_NotThisWay::Main() -- spawn the encounter creature and manage script lifecycle.
// Leaf: ?Main@CM_NotThisWay@CQ_MinionClifftopChaseScript@NScript@@EAEXXZ
// Naming wave 35: identity reg 00da3be0 "M_NotThisWay" in 00da34b0; Alloc 00da6670; vtable 012d7670 slot 1; PDB ?Main@CM_NotThisWay@CQ_MinionClifftopChaseScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CM_NotThisWay::Main (wave3/labels_alloc.tsv); PDB ?Main@CM_NotThisWay@CQ_MinionClifftopChaseScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CM_NotThisWay@@UAEXXZ`; the PDB member since then.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_MinionClifftopChaseScript.h"
// The nested entity class, which the script's header only declares (Ego_r.pdb, 0x1c bytes)
class NScript::CQ_MinionClifftopChaseScript::CM_NotThisWay : public CEntityScriptBase {
protected:
    CQ_MinionClifftopChaseScript* ParentClass;          // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                // +0x18
private:
    virtual void Main();                                // slot 1
};

void NScript::CQ_MinionClifftopChaseScript::CM_NotThisWay::Main()
{
    Game->CreateCreature("CREATURE_BS_GUARD", Me.GetPos(), "GuardNotThisWay", false);
    do {
        Game->NewScriptFrame();
    } while (!IsActiveThreadTerminating());
}
