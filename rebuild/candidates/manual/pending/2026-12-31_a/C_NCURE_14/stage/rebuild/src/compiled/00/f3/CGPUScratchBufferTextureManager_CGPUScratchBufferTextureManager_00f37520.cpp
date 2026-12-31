// CGPUScratchBufferTextureManager::CGPUScratchBufferTextureManager() -- the CBase base constructor, this class's vtable, then fifteen zero words at +4..+0x3c and a cleared flag byte at +0x40
// Leaf: ??0CGPUScratchBufferTextureManager@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F37520, length 80 bytes.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0. Vtable 0x01301CE4 = CGPUScratchBufferTextureManager (rtti-vtables.tsv). Shape: every store after the vtable store (the five
// CArray members, as in the destructor row 0x00F37570), one zero register; `this` is returned.
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_GPU_SCRATCH_RESOURCES_PASS29
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_CTOR
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_PAGES
#include "engine/CGPUScratchBufferTextureManager.h"

CGPUScratchBufferTextureManager::CGPUScratchBufferTextureManager()
    : ShutdownFlag(false)
{
}
