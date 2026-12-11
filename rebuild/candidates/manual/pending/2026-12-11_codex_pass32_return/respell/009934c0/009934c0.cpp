// Leaf: ??$__partial_sort@PAU?$pair@JVCRegisteredBank@CASoundManager@@@std@@U12@V?$CKeyPairCompareLess@JVCRegisteredBank@CASoundManager@@@@@std@@YIXPAU?$pair@JVCRegisteredBank@CASoundManager@@@0@000V?$CKeyPairCompareLess@JVCRegisteredBank@CASoundManager@@@@@Z
// Flags: /Gr
#define FABLE_RETAIL_SOUND_BANK_REGISTER_PASS32
#define FABLE_RETAIL_CASOUNDMANAGER_REGISTEREDBANKS
#define FABLE_RETAIL_CASOUNDMANAGER_ENABLEFLAGS
#define FABLE_RETAIL_CASOUNDMANAGER_SIZE40
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_SOUND_BANK_ASSIGN_PASS32
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_MAKE_HEAP_BODY
#define FABLE_RETAIL_STLP_PARTIAL_SORT_BODY
#define FABLE_RETAIL_STLP_PARTIAL_SORT_INLINE_MAKE_HEAP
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

template void FABLE_FASTCALL std::__partial_sort(Entry*,Entry*,Entry*,Entry*,Compare);
