// std::vector<pair<long, CRegisteredBank> >::push_back
// Leaf: ?push_back@?$vector@U?$pair@JVCRegisteredBank@CASoundManager@@@std@@V?$allocator@U?$pair@JVCRegisteredBank@CASoundManager@@@std@@@2@@std@@QAEXABU?$pair@JVCRegisteredBank@CASoundManager@@@2@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x009936E0. Callees: the record's copy constructor 0x009922F0, _M_insert_overflow 0x00993310.
// Name (NE3, 2026-12-22): the entries are std::pair<long, CASoundManager::CRegisteredBank>, 0x24 bytes, of the sound manager's bank map at +0x30. The nested class,
//   its operator= and the map CVectorMap<long, CRegisteredBank, CKeyPairCompareLess<..> > are public symbols of the Fable Anniversary 360 PDB (lib_sound_manager_base.cpp),
//   and the landed 0x009919C0 (RegisterSoundBank) binds them; the algorithms are STLport 4.6's. Unit of Codex pass 32.
#define FABLE_RETAIL_SOUND_BANK_REGISTER_PASS32
#define FABLE_RETAIL_CASOUNDMANAGER_REGISTEREDBANKS
#define FABLE_RETAIL_CASOUNDMANAGER_ENABLEFLAGS
#define FABLE_RETAIL_CASOUNDMANAGER_SIZE40
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "engine/CASoundManager.h"
typedef CASoundManager::CRegisteredBank BankRecord;
typedef std::pair<long, BankRecord> Entry;

template void std::vector<Entry>::push_back(const Entry&);
