// CASoundManager::CloseAllBanks() -- empty the sound manager's registered-bank map (destroy every {id, bank record} entry; the storage is kept)
// Leaf: ?CloseAllBanks@CASoundManager@@QAEXXZ
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x009918F0, built /Gr.
// Name (agentNF3, 2026-11-10): Fable Anniversary 360 PDB public ?CloseAllBanks@CASoundManager@@QAAXXZ (lib_sound_manager_base.cpp, after
//   ~CASoundManager in the same TU order as TLC) + the TLC body (erases every record); engine/CASoundManager.h BANKLOOKUP declares it.
// Shape: `Banks.clear();` (engine/CVectorMap.h).
// Name (NE3, 2026-12-22): the bank record is the nested class CASoundManager::CRegisteredBank (public symbol of the Fable Anniversary 360 PDB, lib_sound_manager_base.cpp; the
//   landed 0x009919C0 has it), was the descriptive CSoundBankRecord; the row-local models go, engine/CASoundManager.h has the class.
#define FABLE_RETAIL_SOUND_BANK_REGISTER_PASS32
#define FABLE_RETAIL_SOUND_BANK_ASSIGN_PASS32
#define FABLE_RETAIL_CASOUNDMANAGER_REGISTEREDBANKS
#define FABLE_RETAIL_CASOUNDMANAGER_BANKLOOKUP
#define FABLE_RETAIL_CASOUNDMANAGER_ENABLEFLAGS
#define FABLE_RETAIL_CASOUNDMANAGER_SIZE40
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "engine/CASoundManager.h"

void CASoundManager::CloseAllBanks()
{
    RegisteredBanks.clear();
}
