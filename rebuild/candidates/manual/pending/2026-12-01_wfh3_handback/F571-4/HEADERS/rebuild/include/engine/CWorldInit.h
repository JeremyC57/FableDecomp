#ifndef FABLE_ENGINE_CWORLDINIT_H
#define FABLE_ENGINE_CWORLDINIT_H
#include "rebuild_abi.h"
class CMainGameComponent; class CWorld; class CPlayerManager;
class CGameDefinitionManager; class CDisplayEngine;
// Both original PDBs complete CWorldInit: five pointers, public fields, size20.
class CWorldInit { public:
#ifdef FABLE_RETAIL_CWORLDINIT_INLINE_CTOR
 // F571-4 header-lane opt-in (WH3F, row 0x0041735A CMainGameComponent::InitWorld): the default ctor is inline in retail (Ego_r.pdb has no
 // ??0CWorldInit@@QAE@XZ; FableWin.pdb's debug build has it out of line at 0x018A95A0; 0x0041735A stores into the local with no call).
 // Field set: all five zeroed, in declaration order. Retail cannot tell (its one CWorldInit local overwrites Component / PlayerManager, so
 // their zero stores fold away; a 3-field body gives the same bytes); Ego_d's CWorldInit::CWorldInit is 63 bytes, the VC7.1 /Od length of
 // this 5-field body (3 fields: 44, 4 fields: 54).
 CWorldInit() : Component(0), ScavengeWorld(0), PlayerManager(0), DefinitionManager(0), DisplayEngine(0) {}
#else
 CWorldInit();
#endif
 CMainGameComponent* Component;
 const CWorld* ScavengeWorld;
 CPlayerManager* PlayerManager;
 const CGameDefinitionManager* DefinitionManager;
 CDisplayEngine* DisplayEngine;
};
FABLE_STATIC_ASSERT_AT(15, sizeof(CWorldInit)==20);
#endif
