// Leaf: ??$swap@U?$pair@VCUnprovenKey_009928a0@@VCRegisteredBank@CASoundManager@@@std@@@std@@YIXAAU?$pair@VCUnprovenKey_009928a0@@VCRegisteredBank@CASoundManager@@@0@0@Z
// Flags: /Gr
#define FABLE_RETAIL_SOUND_BANK_REGISTER_PASS32
#define FABLE_RETAIL_CASOUNDMANAGER_REGISTEREDBANKS
#define FABLE_RETAIL_CASOUNDMANAGER_ENABLEFLAGS
#define FABLE_RETAIL_CASOUNDMANAGER_SIZE40
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_SOUND_BANK_ASSIGN_PASS32
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_REGISTERED_BANK_UNPROVEN_KEYS_PASS32
#include "engine/CASoundManager.h"

// Descriptive: the historical four-byte key marker is unproven. Both isolated swap bodies have the same decoded instructions.
typedef std::pair<CUnprovenKey_009928a0,CASoundManager::CRegisteredBank> Entry;

template void FABLE_FASTCALL std::swap(Entry&,Entry&);
