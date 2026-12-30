// PoolFree(void* block) -- gives memory back to the sound library's allocator
// Leaf: ?PoolFree@@YIXPAX@Z
// Name: descriptive (libpk has no PDB and no RTTI; GameCODA 2.10 SDK searched: no name), the twin of PoolAlloc 0x00C16670.
#include "engine/LHA_CAllocator.h"
extern LHA::CAllocator* g_pSoundAllocator;                   // 0x0139C960, set by 0x00C16690

void __fastcall PoolFree(void* block) { g_pSoundAllocator->Free(block); }