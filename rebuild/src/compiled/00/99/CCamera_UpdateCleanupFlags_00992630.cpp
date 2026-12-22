// CASoundManager::CRegisteredBank::operator=(const CRegisteredBank&) -- shares the two counted bank pointers of the other record and assigns the four strings
// Leaf: ??4CRegisteredBank@CASoundManager@@QAEAAV01@ABV01@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00992630. Callees: CCharString::operator= 0x0099EFB0 (four times), operator delete 0x00BFE9BC (count blocks).
// Name (NE3, 2026-12-22): the entries are std::pair<long, CASoundManager::CRegisteredBank>, 0x24 bytes, of the sound manager's bank map at +0x30. The nested class,
//   its operator= and the map CVectorMap<long, CRegisteredBank, CKeyPairCompareLess<..> > are public symbols of the Fable Anniversary 360 PDB (lib_sound_manager_base.cpp),
//   and the landed 0x009919C0 (RegisterSoundBank) binds them; the algorithms are STLport 4.6's. Unit of Codex pass 32.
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
