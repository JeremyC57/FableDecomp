// Leaf: ?_M_insert_overflow@?$vector@U?$pair@JVCRegisteredBank@CASoundManager@@@std@@V?$allocator@U?$pair@JVCRegisteredBank@CASoundManager@@@std@@@2@@std@@IAEXPAU?$pair@JVCRegisteredBank@CASoundManager@@@2@ABU32@ABU__false_type@2@I_N@Z
// Flags: /Gr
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
