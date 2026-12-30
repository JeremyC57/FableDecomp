// PoolAlloc(unsigned long size) -- memory from the sound library's allocator
// Leaf: ?PoolAlloc@@YIPAXK@Z
// Name: descriptive (libpk has no PDB and no RTTI; GameCODA 2.10 SDK searched: no name), the spelling of the caller 0x00C28240.
#include "engine/LHA_CAllocator.h"
extern LHA::CAllocator* g_pSoundAllocator;                   // 0x0139C960, set by 0x00C16690

void* __fastcall PoolAlloc(unsigned long size) { return g_pSoundAllocator->Malloc(size); }