// std::__pop_heap over the bank entries -- moves the first entry to result, then sifts the value down from the root
// Leaf: ??$__pop_heap@PAU?$pair@JVCRegisteredBank@CASoundManager@@@std@@U12@V?$CKeyPairCompareLess@JVCRegisteredBank@CASoundManager@@@@H@std@@YIXPAU?$pair@JVCRegisteredBank@CASoundManager@@@0@00U10@V?$CKeyPairCompareLess@JVCRegisteredBank@CASoundManager@@@@PAH@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00992DB0, 98 bytes, __fastcall, `ret 30h`. Callees: the record's copy constructor 0x009922F0, operator= 0x00992630, destructor 0x00992510, __adjust_heap 0x00992B80.
// Name (NE3, 2026-12-22): the entries are std::pair<long, CASoundManager::CRegisteredBank>, 0x24 bytes, of the sound manager's bank map at +0x30. The nested class,
//   its operator= and the map CVectorMap<long, CRegisteredBank, CKeyPairCompareLess<..> > are public symbols of the Fable Anniversary 360 PDB (lib_sound_manager_base.cpp),
//   and the landed 0x009919C0 (RegisterSoundBank) binds them; the algorithms are STLport 4.6's.
#define FABLE_RETAIL_SOUND_BANK_REGISTER_PASS32
#define FABLE_RETAIL_CASOUNDMANAGER_REGISTEREDBANKS
#define FABLE_RETAIL_CASOUNDMANAGER_ENABLEFLAGS
#define FABLE_RETAIL_CASOUNDMANAGER_SIZE40
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_SOUND_BANK_ASSIGN_PASS32
#define FABLE_RETAIL_STLP_HEAP
#include "engine/CASoundManager.h"
typedef CASoundManager::CRegisteredBank BankRecord;
typedef std::pair<long, BankRecord> Entry;
typedef CKeyPairCompareLess<long, BankRecord> Compare;

template void FABLE_FASTCALL std::__pop_heap(Entry*,Entry*,Entry*,Entry,Compare,int*);
