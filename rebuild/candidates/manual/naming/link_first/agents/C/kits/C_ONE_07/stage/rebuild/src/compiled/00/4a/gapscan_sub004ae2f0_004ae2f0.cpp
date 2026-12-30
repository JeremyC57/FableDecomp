// CVectorMap<long, CMusicManager::CRegisteredMusicEntry>::~CVectorMap() -- implicit: a jump to ~vector
// Leaf: ??1?$CVectorMap@JVCRegisteredMusicEntry@CMusicManager@@V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004AE2F0, 5 bytes: `jmp 0x004AE040` (~vector). No call names it.
// Identity: the compiler writes the destructors of CMusicManager's object in this order, and Fable.exe has them in the same order: ~vector
//   0x004AE040, ~CArray 0x004AE250 (the only other 5-byte jump to 0x004AE040), ~CVectorMap 0x004AE2F0, ~CMusicManager 0x004AE3E0, its
//   deleting destructor 0x004AE450.
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CMusicManager.h"
typedef CVectorMap<long, CMusicManager::CRegisteredMusicEntry> CRegisteredMusicMap;
namespace { void EmitDestructor(CRegisteredMusicMap* maps) { delete [] maps; } }   // makes the compiler write the implicit destructor out of line
