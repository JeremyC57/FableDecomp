// CMusicManager::`scalar deleting destructor'(unsigned int) -- destroys RegisteredMusic (+0x1C), releases PSoundDef (+0x18), frees the object when bit 0 of the flags is set
// Leaf: ??_GCMusicManager@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004AE450, length 57 bytes (+ int3 padding); no call or address references.
// Callees: ~vector 0x004AE040 (elements pair<long, CMusicManager::CRegisteredMusicEntry>), the def's virtual slot 1 (Destroy),
//   operator delete 0x00BFE9BC.
// Identity: see 0x004AE3E0 (the same class; its layout in Ego_r.pdb, engine/CMusicManager.h).
// Shape: a class without virtual functions, deleted with `delete` (`??_G`, no class table stored).
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CMusicManager.h"
namespace { void EmitDeletingDestructor(CMusicManager* p) { delete p; } }
