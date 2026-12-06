// CThingCreatureBase::SetUpdateMovementVectorThisFrame(bool) -- set the UpdateMovementVectorThisFrame flag (bit 1 of the +0x15D flag byte).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00661EA0, length 27 bytes, `ret 4`.
// Leaf: ?SetUpdateMovementVectorThisFrame@CThingCreatureBase@@QAEX_N@Z
// Port (agent BEH31, 2026-12-06): the free fastcall stand-in CThing_SetAsGameStatePersisted (a padded local CThing) replaced by the member of
//   Ego_r.pdb 0x0053CCF0 / FableWin.pdb 0x01DA3300 ?SetUpdateMovementVectorThisFrame@CThingCreatureBase@@QAEX_N@Z on the shared
//   engine/CThingCreatureBase.h (FABLE_RETAIL_CTHINGCREATUREBASE_SETUPDATEMOVEMENTVECTORTHISFRAME, declaration only): the Ego_r function
//   order IsInMelee / SetUpdateMovementVectorThisFrame / GetCombatManager const / GetCombatManager is retail's 0x00661E80 / 0x00661EA0 /
//   0x00661EC0 / 0x00661ED0, and Ego_r's layout puts UpdateMovementVectorThisFrame at bit 1 of +0x15D (the byte this body rewrites).
//   Its one caller is 0x0089B780 CGameScriptInterface::EntityTeleportToPosition (`push 0 ; mov ecx,edi ; call`).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_SETUPDATEMOVEMENTVECTORTHISFRAME
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CTCBase.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"

void CThingCreatureBase::SetUpdateMovementVectorThisFrame(bool value)
{
    UpdateMovementVectorThisFrame = value;
}
