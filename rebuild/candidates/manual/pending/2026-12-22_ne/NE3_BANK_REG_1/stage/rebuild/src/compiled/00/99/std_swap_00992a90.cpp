// std::swap of two pairs of a 4-byte key and a CRegisteredBank. No call and no data word reaches it, so the key type is not known; CUnprovenKey_00992a90 marks that. 0x009928A0 has the same bytes, so the two key types differ
// Leaf: ??$swap@U?$pair@VCUnprovenKey_00992a90@@VCRegisteredBank@CASoundManager@@@std@@@std@@YIXAAU?$pair@VCUnprovenKey_00992a90@@VCRegisteredBank@CASoundManager@@@0@0@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00992A90. Callees: the record's copy constructor 0x009922F0, operator= 0x00992630 (twice), destructor 0x00992510.
// Name (NE3, 2026-12-22): the entries are std::pair<long, CASoundManager::CRegisteredBank>, 0x24 bytes, of the sound manager's bank map at +0x30. The nested class,
//   its operator= and the map CVectorMap<long, CRegisteredBank, CKeyPairCompareLess<..> > are public symbols of the Fable Anniversary 360 PDB (lib_sound_manager_base.cpp),
//   and the landed 0x009919C0 (RegisterSoundBank) binds them; the algorithms are STLport 4.6's. Unit of Codex pass 32.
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
typedef std::pair<CUnprovenKey_00992a90,CASoundManager::CRegisteredBank> Entry;

template void FABLE_FASTCALL std::swap(Entry&,Entry&);
