// Leaf: ?InitThingManager@CWorld@@IAE_NXZ
// CWorld::InitThingManager() -- create the world's thing manager, replace (delete) any previous one and make it current
// Retail: Fable.exe @ 0x0049EBF0, 100 bytes. PDB ?InitThingManager@CWorld@@IAE_NXZ (protected)
// Callees: operator new 0x00BFEA1A (0xE8 bytes), CThingManager::CThingManager(const CMainGameComponent&,
// const CGameDefinitionManager&, CWorld&, CPlayerManager&, CNavigatorManager&, unsigned long* seed, unsigned long,
// unsigned long, unsigned long) 0x00523540 (PDB ??0CThingManager@@QAE@ABVCMainGameComponent@@ABVCGameDefinitionManager@@AAVCWorld@@AAVCPlayerManager@@AAVCNavigatorManager@@PAKKKK@Z),
// the old manager's virtual deleting destructor (slot 0, flag 1), the global __fastcall SetCurrentThingManager
// 0x004C74F0.
// CWorld (engine/CWorld.h offsets agree here): Component +0x08, PlayerManager +0x0C, DefinitionManager +0x10,
// PNavigationManager +0x48, PThingManager (scoped_ptr) +0x50; CMainGameComponent WorldSeed +0x1613C (PDB = retail).
// Shape: scoped_ptr::reset -- old pointer read, new one stored, then `delete old` (null test + virtual delete).
#define FABLE_RETAIL_CTHING_SETCURRENTTHINGMANAGER
#include "engine/CThing.h"
class CGameDefinitionManager;
class CPlayerManager;
class CNavigatorManager;
class CWorld;

#define FABLE_RETAIL_CMAINGAMECOMPONENT_SAMPLEBANK_WORLDSEED
#include "engine/CMainGameComponent.h"

class CThingManager { public:
    CThingManager(const CMainGameComponent& component, const CGameDefinitionManager& definitions, CWorld& world,
                  CPlayerManager& players, CNavigatorManager& navigation, unsigned long* seed,
                  unsigned long a, unsigned long b, unsigned long c);   // 0x00523540
    virtual ~CThingManager();
    unsigned char _body[0xe4];                // 0xE8 bytes in all
};

#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_TYPED_MEMBERS
#include "engine/CWorld.h"

bool CWorld::InitThingManager()
{
    PThingManager.reset(new CThingManager(*Component, *DefinitionManager, *this, *PlayerManager, *PNavigationManager,
                                          Component->GetWorldSeed(), 0x100000, 0x1000, 0x800));
    CThing::SetCurrentThingManager(*PThingManager.get());
    return true;
}
