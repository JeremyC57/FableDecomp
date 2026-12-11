// Leaf: ??$__uninitialized_fill_n@PAU?$pair@JVCRegisteredBank@CASoundManager@@@std@@IU12@@std@@YIPAU?$pair@JVCRegisteredBank@CASoundManager@@@0@PAU10@IABU10@ABU__false_type@0@@Z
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

template Entry* FABLE_FASTCALL std::__uninitialized_fill_n(Entry*,unsigned int,const Entry&,const std::__false_type&);
