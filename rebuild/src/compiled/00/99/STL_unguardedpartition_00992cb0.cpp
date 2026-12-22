// std::__unguarded_partition over the bank entries around a pivot entry
// Leaf: ??$__unguarded_partition@PAU?$pair@JVCRegisteredBank@CASoundManager@@@std@@U12@V?$CKeyPairCompareLess@JVCRegisteredBank@CASoundManager@@@@@std@@YIPAU?$pair@JVCRegisteredBank@CASoundManager@@@0@PAU10@0U10@V?$CKeyPairCompareLess@JVCRegisteredBank@CASoundManager@@@@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00992CB0. Callees: the record's operator= 0x00992630, destructor 0x00992510, CCharString copy constructor 0x0099EC30.
// Name (NE3, 2026-12-22): the entries are std::pair<long, CASoundManager::CRegisteredBank>, 0x24 bytes, of the sound manager's bank map at +0x30. The nested class,
//   its operator= and the map CVectorMap<long, CRegisteredBank, CKeyPairCompareLess<..> > are public symbols of the Fable Anniversary 360 PDB (lib_sound_manager_base.cpp),
//   and the landed 0x009919C0 (RegisterSoundBank) binds them; the algorithms are STLport 4.6's. Unit of Codex pass 32.
#define FABLE_RETAIL_SOUND_BANK_REGISTER_PASS32
#define FABLE_RETAIL_CASOUNDMANAGER_REGISTEREDBANKS
#define FABLE_RETAIL_CASOUNDMANAGER_ENABLEFLAGS
#define FABLE_RETAIL_CASOUNDMANAGER_SIZE40
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_SOUND_BANK_ASSIGN_PASS32
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#include "engine/CASoundManager.h"
typedef CASoundManager::CRegisteredBank BankRecord;
typedef std::pair<long, BankRecord> Entry;
typedef CKeyPairCompareLess<long, BankRecord> Compare;

inline CASoundManager::CRegisteredBank::CRegisteredBank(const CRegisteredBank& other)
    : PSoundBank(other.PSoundBank), PLipSyncBank(other.PLipSyncBank),
      SymbolName(other.SymbolName), FileName(other.FileName), SymbolFileName(other.SymbolFileName),
      LipSyncFileName(other.LipSyncFileName)
{
}

template Entry* FABLE_FASTCALL std::__unguarded_partition(Entry*,Entry*,Entry,Compare);
