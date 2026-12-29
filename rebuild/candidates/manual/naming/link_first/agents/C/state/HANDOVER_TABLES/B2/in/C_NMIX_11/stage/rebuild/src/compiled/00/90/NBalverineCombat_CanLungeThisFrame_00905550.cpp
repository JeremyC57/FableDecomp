// NBalverineCombat::CanLungeThisFrame(const CThingCreatureBase& creature) -- whether enough seconds have gone by since the last balverine lunge (SecondsBetweenLunges of the creature's definition, five without one)
// Leaf: ?CanLungeThisFrame@NBalverineCombat@@YI_NABVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00905550, 140 bytes, __fastcall (creature in ecx).
// Name: Ego_r.pdb and FableWin.pdb. LungeLastFrameUsed 0x013BB660: ?LungeLastFrameUsed@NBalverineCombat@@3JA is a public symbol of the three PDBs, and FableWin.exe
//   0x02B3BF75 reads it here; SetLungedThisFrame 0x009054F0 writes it.
// Callees: CDefClassBase::GetSubDef<CBalverineBattleDef> 0x008CD0D0, CWorld::GetFrame 0x0049D870; the definition is released once for each return.
// Shape: the body of GetSubDef has to be in sight: VC7.1 then knows that the address of the handle is not kept.
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingBaseDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CBalverineBattleDef.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"

namespace NBalverineCombat {
extern long LungeLastFrameUsed;                      // 0x013BB660
bool FABLE_FASTCALL CanLungeThisFrame(const CThingCreatureBase& creature)
{
    float seconds = 5.0f;
    CDefPointer<const CBalverineBattleDef> def;
    if (creature.PeekBaseDef().GetSubDef(&def))
        seconds = def->SecondsBetweenLunges;
    if (CWorld::GetFrame() - LungeLastFrameUsed > CMainGameComponent::GetConstantFPS() * seconds)
        return true;
    return false;
}
}
