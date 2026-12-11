// Leaf: ??$__pop_heap@PAU?$pair@JVCRegisteredBank@CASoundManager@@@std@@U12@V?$CKeyPairCompareLess@JVCRegisteredBank@CASoundManager@@@@H@std@@YIXPAU?$pair@JVCRegisteredBank@CASoundManager@@@0@00U10@V?$CKeyPairCompareLess@JVCRegisteredBank@CASoundManager@@@@PAH@Z
// Flags: /Gr
#define FABLE_RETAIL_SOUND_BANK_REGISTER_PASS32
#define FABLE_RETAIL_CASOUNDMANAGER_REGISTEREDBANKS
#define FABLE_RETAIL_CASOUNDMANAGER_ENABLEFLAGS
#define FABLE_RETAIL_CASOUNDMANAGER_SIZE40
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_SOUND_BANK_ASSIGN_PASS32
#define FABLE_RETAIL_STLP_HEAP
#include "engine/CASoundManager.h"
typedef CASoundManager::CRegisteredBank BankRecord;
typedef std::pair<long, BankRecord> Entry;
typedef CKeyPairCompareLess<long, BankRecord> Compare;

template void FABLE_FASTCALL std::__pop_heap(Entry*,Entry*,Entry*,Entry,Compare,int*);
