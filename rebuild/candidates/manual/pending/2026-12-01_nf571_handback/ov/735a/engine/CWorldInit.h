#ifndef FABLE_ENGINE_CWORLDINIT_H
#define FABLE_ENGINE_CWORLDINIT_H
#include "rebuild_abi.h"
class CMainGameComponent; class CWorld; class CPlayerManager;
class CGameDefinitionManager; class CDisplayEngine;
// Both original PDBs complete CWorldInit: five pointers, public fields, size20.
class CWorldInit { public:
#ifdef FABLE_RETAIL_CWORLDINIT_INLINE_CTOR
 // NF571 header-lane opt-in (F571-4, row 0x0041735A CMainGameComponent::InitWorld): the constructor is inline in retail (no
 // ??0CWorldInit call; 0x0041735A stores zeroes into the local before filling it). Body unproven beyond that row's stores.
 CWorldInit() : ScavengeWorld(0), DefinitionManager(0), DisplayEngine(0) {}
#else
 CWorldInit();
#endif
 CMainGameComponent* Component;
 const CWorld* ScavengeWorld;
 CPlayerManager* PlayerManager;
 const CGameDefinitionManager* DefinitionManager;
 CDisplayEngine* DisplayEngine;
};
FABLE_STATIC_ASSERT(sizeof(CWorldInit)==20);
#endif
