// NScript::CQ_OpeningGraveyardSecretPassageScript::FadeObjectUp(CScriptThing thing) -- fade the thing in: every script frame its alpha rises by 0.05 from 0 until it reaches 1, then it is set fully opaque; a terminating thread stops the fade at once
// Inline-budget: `#pragma inline_depth(0)` around the late exit (final test, EntitySetAlpha 1.0, closing brace) -- retail expands ~CScriptThing inline on the in-loop early return but CALLS ~CScriptThing 0x004AA840 on the normal exit. Probes: default inline 133v202 (both exits share one call), FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31 alone 188v202 (both inline), /d2inlT0..60 no match, pragma around the two late statements only 188v202.
// Leaf: ?FadeObjectUp@CQ_OpeningGraveyardSecretPassageScript@NScript@@QAEXVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DCA590, 202 bytes, thiscall, `ret 0Ch` (the CScriptThing by value, destroyed by the callee). Callees:
//   Game (+0x40) slot 7 NewScriptFrame and slot 510 EntitySetAlpha (+0x7F8), CScriptBase::IsActiveThreadTerminating 0x00CB7940, ~CScriptThing.
//   Data: 0.05f 0x0125A15C, 1.0f 0x0122DED8.
// New manifest row (missing-code inventory, kit MC3_SMALL_1): no manifest line held it; the landed CSecretPassageSkeleton::Main 0x00DC93F0 spawns it
//   (CSpawnedFunc1<..., CScriptThing>). Name: Ego_r.pdb + FableWin.pdb, declared by engine/CQ_OpeningGraveyardSecretPassageScript.h.
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_OpeningGraveyardSecretPassageScript.h"

void NScript::CQ_OpeningGraveyardSecretPassageScript::FadeObjectUp(CScriptThing thing)
{
    float alpha = 0.0f;
    do {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
        Game.EntitySetAlpha(thing, alpha, true);
        alpha += 0.05f;
    } while (alpha < 1.0f);
#pragma inline_depth(0)
    if (!IsActiveThreadTerminating())
        Game.EntitySetAlpha(thing, 1.0f, true);
}
#pragma inline_depth()
