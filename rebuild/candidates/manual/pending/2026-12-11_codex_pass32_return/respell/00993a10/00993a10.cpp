// Leaf: ?Sort@?$CVectorMap@JVCRegisteredBank@CASoundManager@@V?$CKeyPairCompareLess@JVCRegisteredBank@CASoundManager@@@@@@QAEXXZ
// Flags: /Gr
#define FABLE_RETAIL_SOUND_BANK_REGISTER_PASS32
#define FABLE_RETAIL_CASOUNDMANAGER_REGISTEREDBANKS
#define FABLE_RETAIL_CASOUNDMANAGER_ENABLEFLAGS
#define FABLE_RETAIL_CASOUNDMANAGER_SIZE40
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT_INLINE
#include "engine/CASoundManager.h"
typedef CASoundManager::CRegisteredBank BankRecord;

template void CVectorMap<long, BankRecord>::Sort();
