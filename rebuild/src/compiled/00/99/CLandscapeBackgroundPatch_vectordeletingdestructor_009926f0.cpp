// std::pair<long, CRegisteredBank>::`scalar deleting destructor' -- compiler-generated: destroys the record at +4, then operator delete when bit 0 of the flags is set
// Leaf: ??_G?$pair@JVCRegisteredBank@CASoundManager@@@std@@QAEPAXI@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x009926F0. Callees: ~CRegisteredBank 0x00992510, operator delete 0x00BFE9BC.
// Name (NE3, 2026-12-22): the entries are std::pair<long, CASoundManager::CRegisteredBank>, 0x24 bytes, of the sound manager's bank map at +0x30. The nested class,
//   its operator= and the map CVectorMap<long, CRegisteredBank, CKeyPairCompareLess<..> > are public symbols of the Fable Anniversary 360 PDB (lib_sound_manager_base.cpp),
//   and the landed 0x009919C0 (RegisterSoundBank) binds them; the algorithms are STLport 4.6's. Unit of Codex pass 32.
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
