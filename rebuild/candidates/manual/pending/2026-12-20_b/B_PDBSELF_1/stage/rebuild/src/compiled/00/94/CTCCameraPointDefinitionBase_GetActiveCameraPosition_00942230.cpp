// CIsVeryCloseMotionlessCreature::CIsVeryCloseMotionlessCreature(CThingAICreature& creature) -- the filter keeps the creature's
//   position and its physics radius
// Leaf: ??0CIsVeryCloseMotionlessCreature@@QAE@AAVCThingAICreature@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00942230, 47 bytes (`ret 4`, returns `this`). Callees: CThing::GetPos() const
//   0x004C73D0, CThing::GetPhysicsTC.
// Identity: FableWin.pdb name (one set = proven) and engine/CIsVeryCloseMotionlessCreature.h (Ego_r.pdb MyPos +0, MyRadius +0xc).
//   Called from CAIStateGroup_KidReactToBlockage::IsRunnable 0x00941FC0, which held a strong same-TU copy of this body before.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCPHYSICSBASE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CIsVeryCloseMotionlessCreature.h"
CIsVeryCloseMotionlessCreature::CIsVeryCloseMotionlessCreature(CThingAICreature& creature):MyPos(creature.GetPos()),MyRadius(creature.GetPhysicsTC()->GetRadius()){}
