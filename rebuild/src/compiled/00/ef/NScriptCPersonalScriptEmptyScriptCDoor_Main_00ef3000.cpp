// CDoor::Main -- open while the hero's hand lamp is lit; close when extinguished, until termination
// Actual CScriptThing/CGameScriptInterface headers. Predicate CIsThingAlive nativeVT012C32F0, copy4ABE90,dtorE241B0.
// Game native slots confirmed in cgsi_slots_aligned.tsv and retail dispatch:7 NewScriptFrame,185 IsHeroHandLampLit,425 OpenDoor,426 CloseDoor.
// SetPredicateF35B10; IsActiveThreadTerminatingF35B30. Native278 bytes.
// Leaf: ?Main@CDoor@CPersonalScript_EmptyScript@NScript@@EAEXXZ
// Naming wave 27 (family main, DECISIONS_W26 D1): Ego_r.pdb / FableWin.pdb nest the entity in its script class and spell
//   Main a private virtual (?Main@CDoor@CPersonalScript_EmptyScript@NScript@@EAEXXZ); the local CEntityScriptBase carries the retail slot list of vtable 0x012C3224
//   (engine/CEntityScriptBase.h). Was: ?Main@CDoor@@QAEXXZ (not nested), the vptr a `void* VTable` member.
// Naming wave 26 (family pred): CEntityScriptBase is the global PDB class (Ego_r.pdb / FableWin.pdb) with
//   ?SetPredicate@CEntityScriptBase@@QAEXABVCPredicateBase@NScript@@@Z 0x00F35B10 and the const
//   ?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ 0x00F35B30; the predicate parameter is an NScript::CPredicateBase.
//   Was: SetPredicate declared on CDoor (?SetPredicate@CDoor@@...), which cast `this` to CEntityScriptBase for the accessor.
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/C3DVector.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/EScriptAIPriority.h"
#include "engine/ETextGroupSelectionMethod.h"
#define FABLE_RETAIL_CPERSONALSCRIPT_EMPTYSCRIPT_ENTITIES
#include "engine/CEmptyData.h"
#if defined(_MSC_VER) && _MSC_VER < 1400
#define for if(0){}else for
#endif
#include "engine/CPersonalScript_EmptyScript.h"
#if defined(_MSC_VER) && _MSC_VER < 1400
#undef for
#endif
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
void NScript::CPersonalScript_EmptyScript::CDoor::Main()
{
    { NScript::CIsThingAlive alive(Me); SetPredicate(alive); }
    Game.NewScriptFrame(); if (IsActiveThreadTerminating()) return;
    while (!IsActiveThreadTerminating()) {
        while (!Game.IsHeroHandLampLit()) { Game.NewScriptFrame(); if (IsActiveThreadTerminating()) return; }
        if (IsActiveThreadTerminating()) return;
        Game.OpenDoor(Me);
        while (Game.IsHeroHandLampLit()) { Game.NewScriptFrame(); if (IsActiveThreadTerminating()) return; }
        if (IsActiveThreadTerminating()) return;
        Game.CloseDoor(Me); Game.NewScriptFrame();
    }
}
