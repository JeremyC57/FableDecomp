// CGameDefinitionManager::~CGameDefinitionManager() -- release the four cached def pointers (+0xdc, +0xd8, +0xd4, +0xd0, in reverse declaration order), then run the CDefinitionManager base destructor (tail jump)
// Leaf: ??1CGameDefinitionManager@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00450BFF, length 115 bytes (a size-optimised TU: unaligned start, `and dword ptr [m],0`).
// Name: Ego_r.pdb 0x00454C5E, FableWin.pdb 0x01913CFF. The destructor is virtual: slot 0 of the class table 0x01232C24 is the deleting destructor 0x00450BE3.
// Callees: each def's virtual slot 1 (Destroy) when its count reaches zero, CDefinitionManager::~CDefinitionManager @ 0x009B02E0.
// Class: engine/CGameDefinitionManager.h. The function stores no class table, so the destructor is the compiler's own.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_PATHLISTS
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_DEFPOINTERS
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_IMPLICIT_DTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CGameDefinitionManager.h"
#pragma optimize("s", on)
namespace {
// Scaffolding, not retail: makes the compiler write the implicit destructor of the class into this object. Never called.
void KillOne(CGameDefinitionManager* manager) { manager->CGameDefinitionManager::~CGameDefinitionManager(); }
}
