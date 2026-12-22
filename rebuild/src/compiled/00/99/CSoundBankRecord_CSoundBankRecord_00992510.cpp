// CASoundManager::CRegisteredBank::~CRegisteredBank() -- destroys the four strings and releases the two counted bank pointers, in reverse member order
// Leaf: ??1CRegisteredBank@CASoundManager@@QAE@XZ
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00992510. Callees: ~CCharString 0x0099EAE0 (four times), operator delete 0x00BFE9BC (count blocks).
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

CASoundManager::CRegisteredBank::~CRegisteredBank()
{
}
