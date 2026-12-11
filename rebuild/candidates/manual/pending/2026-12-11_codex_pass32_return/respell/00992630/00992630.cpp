// Leaf: ??4CRegisteredBank@CASoundManager@@QAEAAV01@ABV01@@Z
// Flags: /Gr
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_SOUND_BANK_REGISTER_PASS32
#define FABLE_RETAIL_CASOUNDMANAGER_REGISTEREDBANKS
#define FABLE_RETAIL_CASOUNDMANAGER_ENABLEFLAGS
#define FABLE_RETAIL_CASOUNDMANAGER_SIZE40
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_SOUND_BANK_ASSIGN_PASS32
#include "engine/CASoundManager.h"

CASoundManager::CRegisteredBank& CASoundManager::CRegisteredBank::operator=(const CRegisteredBank& other)
{
    PSoundBank = other.PSoundBank;
    PLipSyncBank = other.PLipSyncBank;
    SymbolName = other.SymbolName;
    FileName = other.FileName;
    SymbolFileName = other.SymbolFileName;
    LipSyncFileName = other.LipSyncFileName;
    return *this;
}
// Pick-any: VC7.1 emits template copies in the final optimization mode. ReleaseData<CASoundBank> has a 44-byte size-optimized owner at 0042F9A0.
#pragma optimize("s",on)
