// CMusicManager::~CMusicManager() -- implicit: destroys RegisteredMusic (+0x1C), then releases PSoundDef (+0x18)
// Leaf: ??1CMusicManager@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004AE3E0, length 37 bytes, plain `ret`; no call or address references.
// Identity: the vector at +0x1C is destroyed by 0x004AE040, whose elements are pair<long, CMusicManager::CRegisteredMusicEntry>; the
//   counted def pointer at +0x18 is PSoundDef (Ego_r.pdb, engine/CMusicManager.h). 0x004AE450 is the deleting destructor of the same class.
// Shape: members in reverse order; bytes +0x00..+0x17 (CurrentState) are trivially destructible.
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CMusicManager.h"
namespace { void EmitDestructor(CMusicManager* p) { p->CMusicManager::~CMusicManager(); } }   // makes the compiler write the implicit destructor out of line
