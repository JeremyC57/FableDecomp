// NScript::CQ_HeroSoulsArenaScript::CSummonerToKill::Main() -- the summoner of the arena: alive filter on Me; until the arena's cut scene has been played, hold him under scripted control up to the first wave of the attack; then idle
// Leaf: ?Main@CSummonerToKill@CQ_HeroSoulsArenaScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D7DD80, 253 bytes; entity-script Main, slot 1 of the class table 0x012D3C6C, which the class's own Alloc 0x00D7DC90 stores. Name: Ego_r.pdb and FableWin.pdb.
// Callees: CScriptThing copy 0x004ABE90 and destructor 0x004AA840 (the filter's member; class table of the filter 0x012C32F0), SetPredicate 0x00F35B10, IsActiveThreadTerminating
//   0x00F35B30, CBaseObject constructor 0x0099A380, the scripted-thing handle's destructor 0x007E74D0; the game interface's slots 7 NewScriptFrame and 8 StartScriptingEntity.
// Layout: engine/CQ_HeroSoulsArenaScript.h, PlayedArenaCS +0x4c, FirstWaveAttack +0x51; ParentClass +0x14 and PMasterData +0x18.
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
#include "engine/CQ_HeroSoulsArenaScript.h"
#include "engine/CIsThingAlive.h"
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
void NScript::CQ_HeroSoulsArenaScript::CSummonerToKill::Main()
{
    SetPredicate(CIsThingAlive(Me));
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating()) return;
    if (!ParentClass.PlayedArenaCS) {
        if (IsActiveThreadTerminating()) return;
        CScriptGameResourceObjectScriptedThingBase scripted;
        Game->StartScriptingEntity(Me, scripted, SCRIPT_AI_PRIORITY_HIGHEST);
        while (!ParentClass.FirstWaveAttack) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating()) return;
        }
        if (IsActiveThreadTerminating()) return;
    }
    do {
        Game->NewScriptFrame();
    } while (!IsActiveThreadTerminating());
}
