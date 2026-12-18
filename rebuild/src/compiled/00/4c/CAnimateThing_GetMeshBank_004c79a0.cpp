// CThing::PeekGlobalDefinition() const -- the global definition of the current thing manager's definition manager
// Leaf: ?PeekGlobalDefinition@CThing@@IBEABVCGlobalDef@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C79A0, thiscall (this unused): `mov eax,[013B8A1Ch] ; mov ecx,[eax+20h] ; mov eax,[ecx+0D0h] ; ret`.
// Identity: Ego_r.pdb ?PeekGlobalDefinition@CThing@@IBEABVCGlobalDef@@XZ (protected const), which the landed caller 0x006ACA30
//   CThingPlayerCreature::OnCollisionWithObject binds here (engine/CThing.h FABLE_RETAIL_CTHING_PEEKGLOBALDEFINITION note). The
//   static PCurrentThingManager (0x013B8A1C), its DefinitionManager (+0x20, CThingManager::PeekDefinitionManager) and that
//   manager's global def word (+0xD0, CGameDefinitionManager::PeekGlobalDef). The landed free `CAnimateThing_GetMeshBank` over local
//   CThingManager / SubObj models was a stand-in.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CTHING_PEEKGLOBALDEFINITION
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_GLOBAL
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CTHINGMANAGER_LOADSINGLE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CGlobalDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CThingManager.h"

const CGlobalDef& CThing::PeekGlobalDefinition() const
{
    return GetPCurrentThingManager()->PeekDefinitionManager().PeekGlobalDef();
}
