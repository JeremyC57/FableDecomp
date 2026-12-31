// CGPUScratchBufferTextureManager::FreeResourceEntry(long index) -- return a scratch resource slot: push it on FreeTextureSlots, clear the entry (delete its texture and surface), then erase the index from its memory page's resource list
// Leaf: ?FreeResourceEntry@CGPUScratchBufferTextureManager@@AAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F36F40, 233 bytes (+ int3 padding), `ret 4`.
// Name: Ego_r.pdb ?FreeResourceEntry@CGPUScratchBufferTextureManager@@AAEXJ@Z (Ego_r 0x00B3C3D0, private); catalog name
//   "TexturePool_FreeSlot", landed caller 0x00F37030 FreeMemoryPage calls it "FreeTextureSlot".
// Callees: vector<long>::_M_insert_overflow(pos, x, __true_type, 1, true) @ 0x00440990, CTexture::Uninitialise @ 0x009F9F70
//   (CTexture has no out-of-line dtor in the PDB: its inline dtor is the Uninitialise call), operator delete @ 0x00BFE9BC,
//   CSurface virtual deleting dtor (vtable slot 0), memmove @ 0x00BFEAE6 (STLport __copy_trivial inside erase).
// Layout: Ego_r.pdb CGPUScratchBufferTextureManager (88 bytes there) with retail 12-byte STLport vectors: Resources +0x04,
//   MemoryPages +0x10, ScratchPools +0x1c, FreeTexturePageSlots +0x28, FreeTextureSlots +0x34, ShutdownFlag +0x40
//   (as the landed FreeMemoryPage 0x00F37030). CResourceEntry is 0x2c bytes (PDB 44), CResourcePage 0x1c (PDB 32, CArray 12).
// Shape: erase(position) is STLport 4.6 `if (pos + 1 != end()) __copy_trivial(pos + 1, _M_finish, pos)` with the real
//   __copy_trivial (`(__last == __first) ? __result : memmove(...) + n`): its own last==first test is the surviving
//   `cmp eax,ecx` (finish first); a __copy_trivial without that test leaves erase's `cmp ecx,eax`.
// Classes: engine/CGPUScratchBufferTextureManager.h, engine/CTexture.h and engine/CSurface.h. The index operator goes through vector's, as in
//   FableWin.pdb's CArray; with a plain `_M_start[i]` four addresses are written with base and index the other way round.
#include <new>
#include <string.h>
#include <stddef.h>

// std::vector: the shared STLport 4.6 text, so the grow path 0x00440990 written here is the home's bytes.
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_VECTOR_CHAIN_PASS22
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_GPU_SCRATCH_RESOURCES_PASS29
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_PAGES
#include "engine/CGPUScratchBufferTextureManager.h"

void CGPUScratchBufferTextureManager::FreeResourceEntry(long index)
{
    FreeTextureSlots.push_back(index);
    long pageIndex = Resources[index].PageIndex;
    Resources[index].ResourceType = RESOURCE_TYPE_NOT_ALLOCATED;
    delete Resources[index].Texture;
    delete Resources[index].Surface;
    Resources[index].Texture = 0;
    Resources[index].Surface = 0;
    CResourcePage& page = MemoryPages[pageIndex];
    for (unsigned long i = 0; i < page.ResourceList.size(); ++i) {
        if (page.ResourceList[i] == index) {
            page.ResourceList.erase(page.ResourceList.begin() + i);
            return;
        }
    }
}
