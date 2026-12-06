// CWorld::GetPlayer(unsigned long) -- the player with the given number, from the world's player manager
// Leaf: ?GetPlayer@CWorld@@IAEPAVCPlayer@@K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0049D850, 8 bytes, thiscall `ret 4` through the tail call: `mov ecx,[ecx+0Ch] ; jmp
//   CPlayerManager::GetPlayer` (the number stays in the caller's argument slot).
// Name: Ego_r.pdb ?GetPlayer@CWorld@@IAEPAVCPlayer@@K@Z (protected, unsigned long, returns a pointer), NAME_FIXES_QUEUE c610 / land1011bu;
//   23 landed callers (the CWorld::EA* handlers, the event's player byte) and reloc_bindings.tsv (witness 0x00629240) already bind it.
//   Was the stand-in ?_Cons_val_pair_EHeroMorphType_CEntry@@YIXPAX@Z.
// Callee: ?GetPlayer@CPlayerManager@@QAEAAVCPlayer@@J@Z 0x004498C0 (Ego_r.pdb, returns a reference; engine/CPlayerManager.h).
// Layout: engine/CWorld.h retail branch, PlayerManager +0x0C (FABLE_RETAIL_CWORLD_EVENTACTIONS declares GetPlayer).
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_EVENTACTIONS
#include "engine/CWorld.h"
#define FABLE_RETAIL_CPLAYERMANAGER
#include "engine/CPlayerManager.h"

CPlayer* CWorld::GetPlayer(unsigned long number)
{
    return &PlayerManager->GetPlayer(number);
}
