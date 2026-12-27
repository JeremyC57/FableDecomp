// Leaf: ?OnActivateLeaf@CAIStateGroup_MinionBehaviourSad@@UAEXXZ
// CAIStateGroup_MinionBehaviourSad::OnActivateLeaf() -- AddMode(20) 0x0073AE10 on the mode manager that GetCreatureModeManager() gives (+0x24)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0096F020, oracle length 11 bytes.
// Grade: candidate -- generated for a repeated body shape and graded in the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); the batch README records the lane verdict.
//
// Retail bytes:  mov ecx, dword ptr [ecx + 0x24] ; push 0x14 ; call 0x73ae10 ; ret 
// Tiny-body shape `ForwardConstant` synthesised from the instruction pattern. Classes:
// engine/CAIStateGroup_MinionBehaviourSad.h over engine/CAIStateGroupBase.h, and engine/CTCCreatureModeManager.h
// (account C, 2026-12-26); before, a local model with descriptive member names.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBEHAVIOURBASE
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS
#define FABLE_RETAIL_CAISTATEGROUPBEHAVIOURBASE_GETCREATUREMODEMANAGER
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CAISTATEGROUPBEHAVIOURBASE_LEAF
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAIStateGroup_MinionBehaviourSad.h"

void CAIStateGroup_MinionBehaviourSad::OnActivateLeaf()
{
    GetCreatureModeManager()->AddMode(20);
}
