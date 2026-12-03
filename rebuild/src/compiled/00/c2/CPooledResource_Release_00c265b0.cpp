// CPooledResource::Release(CSoundEventManager*) -- if the resource is active it is first deactivated with its manager, then its pool
// allocation (when it holds one) is freed from the manager's pool
// Leaf: ?Release@CPooledResource@@QAEXPAUCSoundEventManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C265B0, 47 bytes (+1 int3). Callers: 0x00C130C7, 0x00C269E8.
// Callees: CPooledResource::IsActive @ 0x00C265A0 (`xor eax,eax ; cmp word ptr [ecx+74h],1 ; sete al`), CPooledResource::Deactivate
//   @ 0x00C26580 (state 2, then the manager's event set Remove), CHandleBasedMemoryPool_012b4098::Free @ 0x00C28690 on the manager's
//   pool at +0x360.
// Identity (descriptive; libpk has no PDB): libpk/CPooledResource.h declares Release(CSoundEventManager*); the manager both callers
//   pass is the libpk CSoundEventManager (the pool at +0x360, the event set at +0x2C). Was spelled on a row-local
//   CPooledResourceManager model of the same object.
// Shape: `call IsActive ; test eax,eax ; mov edi,[esp+0Ch] ; je ; push edi ; call Deactivate` -- ecx is NOT reloaded for the second
//   call: VC7.1 knows a function compiled earlier in the same translation unit (0x00C265A0, eax only) leaves ecx = this. IsActive is
//   therefore defined above with `#pragma auto_inline(off)` and returns a long. The handle is a named local, tested signed (`jl`).
#define FABLE_RETAIL_CPOOLEDRESOURCE_DEACTIVATE
#define FABLE_RETAIL_CPOOLEDRESOURCE_ISACTIVE_P50
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_FREE_P50
#include "libpk/CPooledResource.h"
#include "libpk/CSoundEventManager.h"

#pragma auto_inline(off)
long CPooledResource::IsActive()
{
    return m_state == 1;
}
#pragma auto_inline(on)

void CPooledResource::Release(CSoundEventManager* manager)
{
    if (IsActive())
        Deactivate(manager);
    long handle = m_handle;
    if (handle >= 0)
        manager->m_pool.Free(handle);
}
