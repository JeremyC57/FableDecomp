// NScript::CQ_HeroSoulsMotherScript::CSummonerToKill::Main() -- the summoner of the mother's part: alive filter on Me; wait until the quest's start screen has been shown, then take Me away
// Leaf: ?Main@CSummonerToKill@CQ_HeroSoulsMotherScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D83DC0, 148 bytes; entity-script Main, slot 1 of the class table 0x012D4760, which the class's own Alloc 0x00D83CF0 stores. Name: Ego_r.pdb and FableWin.pdb.
// Callees: CScriptThing copy 0x004ABE90 and destructor 0x004AA840 (the filter's member; class table of the filter 0x012C32F0), SetPredicate 0x00F35B10, IsActiveThreadTerminating
//   0x00F35B30; the game interface's slots 7 NewScriptFrame and 108 RemoveThing.
// Layout: engine/CQ_HeroSoulsMotherScript.h, QuestStartScreened +0x64; ParentClass +0x14 and PMasterData +0x18 (Ego_r.pdb).
// Shape: the filter is a temporary; its destructor is expanded, and ~CScriptThing, only declared here, is called in it.
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#include "engine/EScriptAIPriority.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CQ_HeroSoulsMotherScript.h"
#include "engine/CIsThingAlive.h"
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
class NScript::CQ_HeroSoulsMotherScript::CSummonerToKill : public CEntityScriptBase {
protected:
    CQ_HeroSoulsMotherScript& ParentClass;
    CQ_SunnyvaleMasterData* PMasterData;
private:
    virtual void Main();
};

void NScript::CQ_HeroSoulsMotherScript::CSummonerToKill::Main()
{
    SetPredicate(CIsThingAlive(Me));
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating()) return;
    while (!ParentClass.QuestStartScreened) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
    }
    if (IsActiveThreadTerminating()) return;
    Game->RemoveThing(Me, false, true);
}
