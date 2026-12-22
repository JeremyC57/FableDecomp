// CASoundManager::CRegisteredBank::CRegisteredBank(const CRegisteredBank&) -- copies the two counted bank pointers (each count + 1) and the four strings
// Leaf: ??0CRegisteredBank@CASoundManager@@QAE@ABV01@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x009922F0. Callees: CCharString copy constructor 0x0099EC30 (four times).
// Name (NE3, 2026-12-22): the entries are std::pair<long, CASoundManager::CRegisteredBank>, 0x24 bytes, of the sound manager's bank map at +0x30. The nested class,
//   its operator= and the map CVectorMap<long, CRegisteredBank, CKeyPairCompareLess<..> > are public symbols of the Fable Anniversary 360 PDB (lib_sound_manager_base.cpp),
//   and the landed 0x009919C0 (RegisterSoundBank) binds them; the algorithms are STLport 4.6's. Unit of Codex pass 32.
#define FABLE_RETAIL_SOUND_BANK_REGISTER_PASS32
#define FABLE_RETAIL_CASOUNDMANAGER_REGISTEREDBANKS
#define FABLE_RETAIL_CASOUNDMANAGER_ENABLEFLAGS
#define FABLE_RETAIL_CASOUNDMANAGER_SIZE40
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "engine/CASoundManager.h"

inline CASoundManager::CRegisteredBank::CRegisteredBank(const CRegisteredBank& other)
    : PSoundBank(other.PSoundBank), PLipSyncBank(other.PLipSyncBank),
      SymbolName(other.SymbolName), FileName(other.FileName), SymbolFileName(other.SymbolFileName),
      LipSyncFileName(other.LipSyncFileName)
{
}

// Instantiate the owning pair copy to emit the registered-bank copy as the same selectable COMDAT used by the vector and sort translation units.
template std::pair<long, CASoundManager::CRegisteredBank>::pair(const std::pair<long,CASoundManager::CRegisteredBank>&);
