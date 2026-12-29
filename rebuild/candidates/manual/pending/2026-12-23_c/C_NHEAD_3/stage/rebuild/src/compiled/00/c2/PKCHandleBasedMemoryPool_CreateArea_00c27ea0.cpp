// PKCHandleBasedMemoryPool::CreateArea(void* address, unsigned long size, CHeader* prev, CHeader* next) -- build a free area header at the address covering size bytes (header included), link it between its physical neighbours and return it
// Leaf: ?CreateArea@PKCHandleBasedMemoryPool@@AAEPAVCHeader@1@PAXKPAV21@1@Z
// Name: descriptive (libpk has no PDB or RTTI): Ego_r.pdb names this function CreateArea in the engine twin, CHandleBasedMemoryPool.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C27EA0, 65 bytes (`ret 10h`; `this` is not used). The libpk build of the engine's
//   CHandleBasedMemoryPool (the Ego_r.pdb name set holds `CreateArea(void*, unsigned long, CHeader*, CHeader*)`
//   returning CHeader*); the manifest's "WordWrap_SetCallback" is propagated. Callers: Initialise 0x00C28240 (the
//   whole buffer, no neighbours), ResizeArea 0x00C28290 (the spare tail after an area).
// Shape: the header words are stored in the engine's CreateInitialFreeArea order (size - 0x20, padding, 'N' status,
//   lock flag, both physical links, the resource last), then each non-null neighbour is pointed back at the area.
#define FABLE_RETAIL_PKC_POOL_ENGINE_TWIN
#define FABLE_RETAIL_LIBPK_POOL_AREAS
#include "libpk/PKCHandleBasedMemoryPool.h"

PKCHandleBasedMemoryPool::CHeader* PKCHandleBasedMemoryPool::CreateArea(void* address, unsigned long size, CHeader* prev, CHeader* next)
{
    CHeader* area = (CHeader*)address;
    area->Size = size - sizeof(CHeader);
    area->Padding = 0;
    area->Status = 'N';
    area->Locked = 0;
    area->PrevContiguous = prev;
    area->NextContiguous = next;
    area->Resource = 0;
    if (prev)
        prev->NextContiguous = area;
    if (next)
        next->PrevContiguous = area;
    return area;
}
