// Leaf: ??_G?$pair@JVCRegisteredBank@CASoundManager@@@std@@QAEPAXI@Z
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

namespace { void DestroyBankEntry(Entry* entry) { delete entry; } }
