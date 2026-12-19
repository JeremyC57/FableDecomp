// NScript::CQ_NewOakValeIntroScript::WatchBarrels() -- wait for the NOVI_Barrel things, then until the attack is over count
//   each barrel the hero breaks: the first counts as a bad deed, the second-to-last drops a gold coin into a remaining barrel,
//   and in between (the last three before it) each break spawns a two-health stag beetle at the broken barrel.
// Leaf: ?WatchBarrels@CQ_NewOakValeIntroScript@NScript@@QAEXXZ
// Flags: /O2 /Oy /W3
//
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DBE890, 647 bytes. Ego_r.pdb 0x00DE7C90 ?WatchBarrels@CQ_NewOakValeIntroScript@NScript@@QAEXXZ.
// Identity: Ego_r.pdb 0x00DE7C90 + FableWin.pdb 0x03806A40, the same symbol.
// Shape: read from the FableWin Debug donor. The first wait is the generated `while (!(count > 0)) { NewScriptFrame(); T; } T;` (donor
//   0x03806A9E: `xor ecx,ecx; setg cl; add ecx,1`). The main loop is the generated `if (false) {} else for (;; NewScriptFrame()) { T; ... } T;`
//   (donor 0x03806B4F: `xor ecx,ecx; je` round a for(;;) whose exit runs the trailing terminate check at 0x03806D43). The folded constant
//   arm is what makes c2 expand ~vector<CScriptThing> at the first wait's return and at the function end and call 0x008AC970 at the
//   post-wait and AttackOver returns, as retail does (a plain `while (!IsActiveThreadTerminating())` gave 596 bytes).
// Callees: CScriptBase::IsActiveThreadTerminating; vector<CScriptThing> ctor 0x008AC5A0 / dtor 0x008AC970; AddBadDeed (this class).
// Local names (descriptive; FableWin BPREL records not read): barrels, numBarrels, barrelsBroken, barrel, beetle.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_BARRELMAN_THERESA
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_NewOakValeIntroScript.h"

#define WB_T if (IsActiveThreadTerminating()) return
void NScript::CQ_NewOakValeIntroScript::WatchBarrels()
{
    std::vector<CScriptThing> barrels;
    while (!(Game.GetAllThingsWithScriptName("NOVI_Barrel", barrels) > 0)) {
        Game.NewScriptFrame();
        WB_T;
    }
    WB_T;
    long numBarrels = barrels.size();
    BarrelBrokenInstantaneous = false;
    long barrelsBroken = 0;
    if (false) {} else for (;; Game.NewScriptFrame()) {
        WB_T;
        if (AttackOver)
            return;
        if (BarrelBrokenInstantaneous) {
            ++barrelsBroken;
            BarrelBrokenInstantaneous = false;
            if (barrelsBroken == 1) {
                AddBadDeed(BD_BARREL_BREAKING);
            } else if (barrelsBroken == numBarrels - 1) {
                CScriptThing barrel = Game.GetThingWithScriptName("NOVI_Barrel");
                Game.AddItemToContainer(barrel, "OBJECT_GOLD_1");
            } else if (barrelsBroken > numBarrels - 4) {
                CScriptThing beetle = Game.CreateCreature("CREATURE_OAKVALE_STAG_BEETLE", BarrelBrokenPos, "NOVI_CreatedBeetle", false);
                Game.EntitySetMaxHealth(beetle, 2.0f, true);
            }
        }
    }
    WB_T;
}
