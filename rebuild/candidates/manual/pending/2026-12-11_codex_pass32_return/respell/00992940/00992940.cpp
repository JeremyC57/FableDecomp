// Leaf: ??$__push_heap@PAU?$pair@JVCRegisteredBank@CASoundManager@@@std@@HU12@V?$CKeyPairCompareLess@JVCRegisteredBank@CASoundManager@@@@@std@@YIXPAU?$pair@JVCRegisteredBank@CASoundManager@@@0@HHU10@V?$CKeyPairCompareLess@JVCRegisteredBank@CASoundManager@@@@@Z
// Flags: /Gr
#define FABLE_RETAIL_SOUND_BANK_REGISTER_PASS32
#define FABLE_RETAIL_CASOUNDMANAGER_REGISTEREDBANKS
#define FABLE_RETAIL_CASOUNDMANAGER_ENABLEFLAGS
#define FABLE_RETAIL_CASOUNDMANAGER_SIZE40
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_SOUND_BANK_ASSIGN_PASS32
#define FABLE_RETAIL_STLP_ASTAR_PUSHHEAP_PASS23
#include "engine/CASoundManager.h"
typedef CASoundManager::CRegisteredBank BankRecord;
typedef std::pair<long, BankRecord> Entry;
typedef CKeyPairCompareLess<long, BankRecord> Compare;

template void FABLE_FASTCALL std::__push_heap(Entry*,int,int,Entry,Compare);
