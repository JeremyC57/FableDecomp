// Leaf: ?Initialise@CAIStateGroup_WhisperRetreat@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z
// CAIStateGroup_WhisperRetreat::Initialise(CAIBrain&, CThingAICreature&, long, EScriptAIPriority, const CCharString&) -- clear the
// hit count and the frame of the last hit, then run the base initialisation with the same arguments.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0096A250, 13 bytes: `xor eax,eax` / NumHits +0x28 / FrameOfLastHit +0x2C, then the base call
//   tail-jumps to CAIStateGroup_EnemyCreatureBase::Initialise 0x0091D820 with the caller's five stack arguments.
// Names: Ego_r.pdb + FableWin.pdb ?Initialise@CAIStateGroup_WhisperRetreat@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z
//   (vtable 0x0128CDCC slot 1) and ?Initialise@CAIStateGroup_EnemyCreatureBase@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z
//   (0x0091D820). wfr3 C11: the stand-in `struct C` / `base_init` give way to the polymorphic class of
//   engine/CAIStateGroup_WhisperRetreat.h (the landed sibling 0x0090188B's define set).
#define FABLE_RETAIL_CAISTATEGROUP_WHISPERRETREAT_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_VIRTUAL_MODEL
#include "engine/CAIStateGroup_WhisperRetreat.h"
void CAIStateGroup_WhisperRetreat::Initialise(CAIBrain& brain, CThingAICreature& creature, long priority,
                                              EScriptAIPriority scriptPriority, const CCharString& name)
{
    NumHits = 0;
    FrameOfLastHit = 0;
    CAIStateGroup_EnemyCreatureBase::Initialise(brain, creature, priority, scriptPriority, name);
}
