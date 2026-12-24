// NCreatureAction::CActionEventCameraShake::Dispatch(CCreatureActionBase&) -- starts a camera shake at the acting creature's position unless the creature is gone or dead
// Leaf: ?Dispatch@CActionEventCameraShake@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00871250, 59 bytes, thiscall; slot 1 of its class table.
// Name: Ego_r.pdb and FableWin.pdb. The row had a context class of its own as argument and no namespace.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (on PCreature, +8 of the action), CThing::GetPos @ 0x004C73D0,
// CTCDRumble::Create @ 0x007F1B70 (__fastcall: position and strength in registers, length and the global flag on the stack).
#define FABLE_RETAIL_EPIC_SPELL_FRAME_PASS31
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CBASECLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_GETPCREATURE
#define FABLE_RETAIL_C3DVECTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/NCreatureActionEvents.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CTCDRumble.h"

void NCreatureAction::CActionEventCameraShake::Dispatch(CCreatureActionBase& action)
{
    const CThing* pthing = action.GetPCreature();
    if (pthing && !pthing->IsDead())
        CTCDRumble::Create(pthing->GetPos(), Strength, Length, Global);
}
