// Leaf: ?erase@?$vector@U?$pair@JVCRegisteredBank@CASoundManager@@@std@@V?$allocator@U?$pair@JVCRegisteredBank@CASoundManager@@@std@@@2@@std@@QAEPAU?$pair@JVCRegisteredBank@CASoundManager@@@2@PAU32@0@Z
// Flags: /Gr
#define FABLE_RETAIL_SOUND_BANK_REGISTER_PASS32
#define FABLE_RETAIL_CASOUNDMANAGER_REGISTEREDBANKS
#define FABLE_RETAIL_CASOUNDMANAGER_ENABLEFLAGS
#define FABLE_RETAIL_CASOUNDMANAGER_SIZE40
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_SOUND_BANK_ASSIGN_PASS32
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "engine/CASoundManager.h"
typedef CASoundManager::CRegisteredBank BankRecord;
typedef std::pair<long, BankRecord> Entry;

template Entry* std::vector<Entry>::erase(Entry*,Entry*);
