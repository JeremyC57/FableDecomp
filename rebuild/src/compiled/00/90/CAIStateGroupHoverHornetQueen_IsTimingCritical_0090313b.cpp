// CAIStateGroup_HoverHornetQueen::IsTimingCritical() const: vftable slot 7 of CAIStateGroup_HoverHornetQueen (retail RTTI); returns TimingCritical (+0x60).
// Leaf: ?IsTimingCritical@CAIStateGroup_HoverHornetQueen@@UBE_NXZ
// Naming (PLAN5 agent A, E3): was a stand-in member (?M@C_0090313b@@QAEEXZ) on a local model; now the override declared in
// engine/CAIStateGroup_HoverHornetQueen.h behind FABLE_RETAIL_CAISTATEGROUP_HOVERHORNETQUEEN_ISTIMINGCRITICAL (the define prefix of the landed 0x0095A6C0).
// Size mode: 0x0090313B is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_COMBATPERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_VSLOTS
#define FABLE_RETAIL_CAISTATEGROUP_HOVERHORNETQUEEN_ATTACK_PASS23
#define FABLE_RETAIL_CAISTATEGROUP_HOVERMOVEMENTBASE_ATTACK_PASS23
#define FABLE_RETAIL_CAISTATEGROUP_HOVERHORNETQUEEN_ISTIMINGCRITICAL
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIStateGroup_HoverHornetQueen.h"

bool CAIStateGroup_HoverHornetQueen::IsTimingCritical() const
{
    return TimingCritical;
}
