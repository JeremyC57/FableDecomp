// CAIStateGroupBehaviourBase::UpdateFocusAttentionOnThingEmote() -- focus attention on the target thing (actively), then play the emote.
// Leaf: ?UpdateFocusAttentionOnThingEmote@CAIStateGroupBehaviourBase@@IAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00957B80, 24 bytes, __thiscall: `call 0x009578A0 ; test al,al ; je ; mov ecx,esi ; pop esi ;
//   jmp 0x00957A20` (the tail call), else `xor al,al`. No code or data reference reaches it in retail (unreferenced, kept without /Gy).
// Port (agent BEH30, 2026-12-06): HEAD's row was CAIStateGroup_HandyMan::IsRunnable through a made-up helper class
//   (?IsRunnable@CAIStateGroup_HandyMan_Methods@@QAE_NXZ) binding two free __fastcall stand-ins. Evidence for the real name:
//   - Ego_r.pdb 0x0097C790 + FableWin.pdb 0x02C03EE0 ?UpdateFocusAttentionOnThingEmote@CAIStateGroupBehaviourBase@@IAE_NXZ.
//   - Ego_r's order matches retail's address for address: UpdateFocusAttentionOnThingActive 0x0097C430 / 0x009578A0, Initialise 0x0097C500 /
//     0x00957940, UpdateEmote 0x0097C610 / 0x00957A20, this 0x0097C790 / 0x00957B80, then CAIStateGroup_MinionBehaviourCrowdBase::Initialise
//     0x0097C7B0 / 0x00957BB0 and Cleanup 0x0097C7F0 / 0x00957BE0. HandyMan's IsRunnable is slot 11 0x0091B170 (engine/CAIStateGroup_HandyMan.h).
//   - The body calls exactly the two landed siblings: 0x009578A0 ?UpdateFocusAttentionOnThingActive@CAIStateGroupBehaviourBase@@IAE_NXZ and
//     0x00957A20 ?UpdateEmote@CAIStateGroupBehaviourBase@@IAE_NXZ (were ?helper_91a6f0_009578a0@@ / ?tail_91b010_00957a20@@ stand-ins).
//   Add-only FABLE_RETAIL_CAISTATEGROUPBEHAVIOURBASE_UPDATEFOCUSATTENTIONONTHINGEMOTE (engine/CAIStateGroupBehaviourBase.h) declares it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBEHAVIOURBASE
#define FABLE_RETAIL_CAISTATEGROUPBEHAVIOURBASE_UPDATEEMOTE
#define FABLE_RETAIL_CAISTATEGROUPBEHAVIOURBASE_UPDATEFOCUSATTENTIONONTHINGEMOTE
#include "engine/CThing.h"
#include "engine/CAIStateGroupBehaviourBase.h"

bool CAIStateGroupBehaviourBase::UpdateFocusAttentionOnThingEmote()
{
    if (UpdateFocusAttentionOnThingActive())
        return UpdateEmote();
    return false;
}
