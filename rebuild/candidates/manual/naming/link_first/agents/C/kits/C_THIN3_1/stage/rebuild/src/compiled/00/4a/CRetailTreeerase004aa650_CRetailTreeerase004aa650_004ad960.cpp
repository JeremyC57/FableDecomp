// CBulletTimeManager::~CBulletTimeManager(void) -- the destructor that the compiler writes: it destroys BulletTimeInfoMap at +0x00
// Leaf: ??1CBulletTimeManager@@QAE@XZ
// Name: FableWin.pdb (one PDB); Ego_r.pdb and FableWin.pdb both flag the function as compiler-generated.
// Retail: Fable.exe (TLC, VC7.1) @ 0x004AD960, 66 bytes, thiscall.
// Callees: _Rb_tree::_M_erase 0x004AA650, operator delete 0x00BFEA14.
// Home: pick-any, because the original compiler wrote it (owner, 2026-12-19).
#define FABLE_RETAIL_CBULLETTIMEMANAGER
#define FABLE_RETAIL_CBULLETTIMEMANAGER_INTERPOLATE
#define FABLE_RETAIL_STLP_MAP_EMPTY
#define FABLE_RETAIL_STLP_SET_EMPTY
#define FABLE_RETAIL_CBULLETTIMEMANAGER_CTOR
#include "engine/CBulletTimeManager.h"

// Not retail: a function that is never called. `delete[]` hands the destructor's address to the compiler's array helper, so VC7.1 writes the destructor out of line.
namespace {
void DestroyAll(CBulletTimeManager* managers) { delete[] managers; }
}
