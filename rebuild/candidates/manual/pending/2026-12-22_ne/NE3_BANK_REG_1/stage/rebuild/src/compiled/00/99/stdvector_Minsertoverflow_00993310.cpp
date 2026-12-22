// std::vector<pair<long, CRegisteredBank> >::_M_insert_overflow: grows the vector and inserts
// Leaf: ?_M_insert_overflow@?$vector@U?$pair@JVCRegisteredBank@CASoundManager@@@std@@V?$allocator@U?$pair@JVCRegisteredBank@CASoundManager@@@std@@@2@@std@@IAEXPAU?$pair@JVCRegisteredBank@CASoundManager@@@2@ABU32@ABU__false_type@2@I_N@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00993310. Callees: __uninitialized_copy 0x00992750 (twice), __uninitialized_fill_n 0x009927F0, the record's copy constructor 0x009922F0 and destructor 0x00992510, the allocator's 0x00BFEA0E and 0x00BFEA14.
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
typedef CASoundManager::CRegisteredBank BankRecord;
typedef std::pair<long, BankRecord> Entry;

inline CASoundManager::CRegisteredBank::CRegisteredBank(const CRegisteredBank& other)
    : PSoundBank(other.PSoundBank), PLipSyncBank(other.PLipSyncBank),
      SymbolName(other.SymbolName), FileName(other.FileName), SymbolFileName(other.SymbolFileName),
      LipSyncFileName(other.LipSyncFileName)
{
}

template void std::vector<Entry>::_M_insert_overflow(Entry*,const Entry&,const std::__false_type&,unsigned int,bool);
