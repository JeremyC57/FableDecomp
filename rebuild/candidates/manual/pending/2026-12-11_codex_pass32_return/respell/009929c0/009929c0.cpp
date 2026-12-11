// Leaf: ??$__copy_backward@PAU?$pair@JVCRegisteredBank@CASoundManager@@@std@@PAU12@H@std@@YIPAU?$pair@JVCRegisteredBank@CASoundManager@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Flags: /Gr
#define FABLE_RETAIL_SOUND_BANK_REGISTER_PASS32
#define FABLE_RETAIL_CASOUNDMANAGER_REGISTEREDBANKS
#define FABLE_RETAIL_CASOUNDMANAGER_ENABLEFLAGS
#define FABLE_RETAIL_CASOUNDMANAGER_SIZE40
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_SOUND_BANK_ASSIGN_PASS32
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#include "engine/CASoundManager.h"
typedef CASoundManager::CRegisteredBank BankRecord;
typedef std::pair<long, BankRecord> Entry;

template Entry* FABLE_FASTCALL std::__copy_backward(Entry*,Entry*,Entry*,const std::random_access_iterator_tag&,int*);
