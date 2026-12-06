// Leaf: ?InitStateGroup@CAIStateGroup_WorkAtSchool@@MAEXABVCWorld@@AAVCThingAICreature@@@Z
// Respell + port (agent BEH11, from agent BEH10's held respell; NAME_FIXES_QUEUE PRIORITY beh8; T3 nf324 own-port line of this address): was
//   ?CAIStateGroup_WorkAtSchool_InitStateGroup@@YGXHH@Z, a free-function stand-in; the PDB spelling (Ego_r + FableWin) at retail vftable 0x0128BC08
//   slot 13 = 0x009425E0. Empty body (`ret 8`). R522-7: the class is polymorphic, so it comes from engine/CAIStateGroup_WorkAtSchool.h's landed
//   retail branch (_MOVE, on CAIStateGroupBase) + the new add-only nested opt-in _INITSTATEGROUP (the override declaration), not a local class.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_WORKATSCHOOL_MOVE
#define FABLE_RETAIL_CAISTATEGROUP_WORKATSCHOOL_INITSTATEGROUP
#include "engine/CAIStateGroup_WorkAtSchool.h"
void CAIStateGroup_WorkAtSchool::InitStateGroup(const CWorld& world, CThingAICreature& creature) {}
