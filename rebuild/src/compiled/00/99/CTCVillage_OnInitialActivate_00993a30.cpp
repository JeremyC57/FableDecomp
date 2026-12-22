// CVectorMap<long, CRegisteredBank>::Update() -- sorts the entries by key when they are marked unsorted, then clears the mark
// Leaf: ?Update@?$CVectorMap@JVCRegisteredBank@CASoundManager@@V?$CKeyPairCompareLess@JVCRegisteredBank@CASoundManager@@@@@@QAEXXZ
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00993A30, 32 bytes. Callees: std::sort 0x009939B0.
// Name (NE3, 2026-12-22): was the propagated CTCVillage::OnInitialActivate. It tests the mark +0x0D, passes begin, end and the comparator byte +0x0C to the bank map's sort
//   0x009939B0 and clears the mark: the body of CVectorMap::Update (FableWin.pdb ?Update@?$CVectorMap@..@@QAEXXZ, other instances). 0x00993A10 next to it is Sort, without the test.
//   The entries are std::pair<long, CASoundManager::CRegisteredBank>, 0x24 bytes, of the sound manager's bank map at +0x30. The nested class,
//   its operator= and the map CVectorMap<long, CRegisteredBank, CKeyPairCompareLess<..> > are public symbols of the Fable Anniversary 360 PDB (lib_sound_manager_base.cpp),
//   and the landed 0x009919C0 (RegisterSoundBank) binds them; the algorithms are STLport 4.6's.
#define FABLE_RETAIL_SOUND_BANK_REGISTER_PASS32
#define FABLE_RETAIL_CASOUNDMANAGER_REGISTEREDBANKS
#define FABLE_RETAIL_CASOUNDMANAGER_ENABLEFLAGS
#define FABLE_RETAIL_CASOUNDMANAGER_SIZE40
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_INSERT
#include "engine/CASoundManager.h"
typedef CASoundManager::CRegisteredBank BankRecord;

template void CVectorMap<long, BankRecord>::Update();
