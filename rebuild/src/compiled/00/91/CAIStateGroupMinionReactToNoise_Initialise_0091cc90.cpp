// CAIStateGroup_MinionReactToNoise::Initialise(CAIBrain&, CThingAICreature&, long, EScriptAIPriority, const CCharString&) @ 0x0091CC90
// Leaf: ?Initialise@CAIStateGroup_MinionReactToNoise@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z
// disasm: xor al,al; mov [ecx+0x21],al; mov [ecx+0x20],al; mov [ecx+0x24],0xffffff88; jmp 0x008FCEC0 (CAIStateGroupBase::Initialise)
// Clear the two noise flags, seed FrameOfLastInteraction, then the base Initialise with the same five arguments (a tail jump).
// Respell (agent BEH60, 2026-12-07): was ?Initialise@CAIStateGroup_MinionReactToNoise_Methods@@QAEXXZ (made-up stand-in class, no parameters) calling the
//   stand-in @FableReactBaseInit_91cc90@4; the PDB spelling (Ego_r + FableWin) at retail vftable 0x0128A104 slot 1, on the header's existing
//   FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTONOISE_VIRTUAL_MODEL over the polymorphic CAIStateGroupBase (_MEMBERS: the base Initialise 0x008FCEC0).
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTONOISE_VIRTUAL_MODEL
#include "engine/CAIStateGroup_MinionReactToNoise.h"

void CAIStateGroup_MinionReactToNoise::Initialise(CAIBrain& brain, CThingAICreature& creature, long priority, EScriptAIPriority scriptPriority,
                                                  const CCharString& name)
{
    FoundNoiseMaker = false;
    InvestigatingNoise = false;
    FrameOfLastInteraction = -120;
    CAIStateGroupBase::Initialise(brain, creature, priority, scriptPriority, name);
}
