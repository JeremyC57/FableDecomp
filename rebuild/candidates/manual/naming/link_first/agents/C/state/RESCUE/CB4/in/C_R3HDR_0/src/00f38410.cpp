// std::_Construct(CGPUScratchBufferTextureManager::CResourcePage*, const CGPUScratchBufferTextureManager::CResourcePage&) -- placement copy of a scratch-buffer page: pool, resource list (out-of-line CArray copy), next free address, free size, auto-restore flag
// Retail: Fable.exe @ 0x00F38410, 47 bytes; __fastcall-shaped STLport helper (ecx = element slot, edx = source element).
// Callees: CArray<long> copy ctor @ 0x00514160.
// Leaf: ??$_Construct@UCResourcePage@CGPUScratchBufferTextureManager@@U12@@std@@YIXPAUCResourcePage@CGPUScratchBufferTextureManager@@ABU12@@Z
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_GPU_SCRATCH_RESOURCES_PASS29
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_RESOURCEPAGE
#include "stlport/fable_containers.h"
#include "engine/C2DExtentsI.h"
#include "engine/CPixelFormat.h"
#include "engine/ESurfacePool.h"
#include "engine/CGPUScratchBufferTextureManager.h"

template void __fastcall std::_Construct(CGPUScratchBufferTextureManager::CResourcePage*, const CGPUScratchBufferTextureManager::CResourcePage&);
