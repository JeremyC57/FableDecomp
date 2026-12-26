// NCreatureAction::CActionEventCameraShake::Dispatch(CCreatureActionBase&) -- starts a camera shake at the creature's (bone) position unless the thing is gone or flagged dead
// Leaf: ?Dispatch@CActionEventCameraShake@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00871250, length 59 bytes.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (on PCreature, +8 of the
// action), CThing::GetPos @ 0x004C73D0 (Ego_r.pdb; the "CVertexBufferWin32::DoSizeof" label is propagated),
// CreateCameraShake @ 0x007F1B70 (__fastcall(position, strength, bone, flag): `ret 8`, so the bone and flag pushes are
// its two stack parameters, evaluated before the register pair; labelled "Create").
// Shape: the thing is fetched, null-tested and its one-bit flag at +0x91 tested (a branch on a
// bitfield); the byte member at +0x1c is zero-extended (`xor ecx,ecx ; mov cl`) for an unsigned char
// parameter and pushed first (last argument), the long at +0x18 second; the position result feeds
// the __fastcall creator with the strength at +0x14 in edx.
#define FABLE_RETAIL_ACTION_EVENT_SHOT_PASS30
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CBASECLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_GETPCREATURE
#define FABLE_RETAIL_RUMBLE_CREATE_PASS31
#define FABLE_RETAIL_IS_THING_ALIVE
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/NCreatureActionEvents.h"
#include "engine/CTCDRumble.h"
#include "engine/ThingAlive.h"

void NCreatureAction::CActionEventCameraShake::Dispatch(CCreatureActionBase& action)
{
    const CThingCreatureBase* creature = action.GetPCreature();
    if (IS_THING_ALIVE(creature))
        CTCDRumble::Create(creature->GetPos(), Strength, Length, Global);
}
