// CThingPlayerCreature::GetTargetPosition() -- the point others aim at: the hero's position raised by the radius of its physics component (+0x34)
// Retail: Fable.exe (TLC, VC7.1) @ 0x006A9520, 40 bytes. Callee: CThingPhysical::PeekPos() @ 0x006A4D00.
// Identity (LF17, link-first group 1): this body and 0x0082FE60 are byte-identical and both landed as
//   ?GetTargetPosition@CThingAICreature@@QBE?AVC3DVector@@XZ (one spelling at two addresses). Retail does not fold, so they are two
//   functions. Ego_r.pdb has two 40-byte procs: CThingAICreature::GetTargetPosition (thing_ai_creature.obj proc 5, between
//   WorldUpdateBulletTime and DrawIsDisplayingInformation) and CThingPlayerCreature::GetTargetPosition (thing_player_creature.obj proc 8, between
//   CopyGameState / EditWorldUpdate and DrawUpdate / DrawIsDisplayingInformation / FeelsGravity); FableWin.pdb has both spellings too.
//   0x006A9520 sits in the CThingPlayerCreature run (0x006A94B0 CopyGameState, 0x006A9550 DrawUpdate, 0x006A9560 DrawIsDisplayingInformation,
//   0x006A9570 FeelsGravity, all agree_pdb), 0x0082FE60 in the CThingAICreature run (0x0082FD90 WorldUpdateBulletTime, 0x0082FE90
//   DrawIsDisplayingInformation). So this address is CThingPlayerCreature's; 0x0082FE60 keeps the CThingAICreature spelling.
// Shape: a hidden-pointer C3DVector built field by field in a named local (x and y loaded first, then `radius + z`, folded into
//   `fxch st(2)` and three `fstp`). Moved off the row-local CThing / CThingAICreature model onto the shared headers.
// Leaf: ?GetTargetPosition@CThingPlayerCreature@@QBE?AVC3DVector@@XZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE_GETTARGETPOSITION
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCPHYSICSBASE
#include "fable_string.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCPhysicsBase.h"

C3DVector CThingPlayerCreature::GetTargetPosition() const
{
    const C3DVector& position = PeekPos();
    C3DVector target;
    target.X = position.X;
    target.Y = position.Y;
    target.Z = PhysicsTC->GetRadius() + position.Z;
    return target;
}
