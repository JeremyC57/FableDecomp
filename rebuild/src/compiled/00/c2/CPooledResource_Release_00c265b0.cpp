// CPooledResource::Release(CSoundEventManager*) -- if the resource is active it is first deactivated with its manager, then its pool
// allocation (when it holds one) is freed from the manager's pool
// Leaf: ?Release@CPooledResource@@QAEXPAUCSoundEventManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C265B0, 47 bytes (+1 int3). Callers: 0x00C130C7, 0x00C269E8.
// Callees: CPooledResource::IsActive @ 0x00C265A0 (`xor eax,eax ; cmp word ptr [ecx+74h],1 ; sete al`), CPooledResource::Deactivate
//   @ 0x00C26580 (state 2, then the manager's event set Remove), PKCHandleBasedMemoryPool::Free @ 0x00C28690 on the manager's
//   pool at +0x360.
// Identity (descriptive; libpk has no PDB): libpk/CPooledResource.h declares Release(CSoundEventManager*); the manager both callers
//   pass is the libpk CSoundEventManager (the pool at +0x360, the event set at +0x2C). Was spelled on a row-local
//   CPooledResourceManager model of the same object.
// Shape: `call IsActive ; test eax,eax ; mov edi,[esp+0Ch] ; je ; push edi ; call Deactivate` -- ecx is NOT reloaded for the second
//   call: VC7.1 knows a function compiled earlier in the same translation unit (0x00C265A0, eax only) leaves ecx = this. IsActive is
//   therefore defined above with `#pragma auto_inline(off)` and returns a long. The handle is a named local, tested signed (`jl`).
// TU (strong-copy rows, 2026-12-22): Option S. This file also holds IsActive 0x00C265A0 and the two event handlers 0x00C265E0 / 0x00C26630 (slots 1 and 4 of
//   vtable 0x012B3FDC); their rows include it. Likely one source file, not proven (libpk has no PDB): one address run, and none of the three callers matches
//   unless the compiler has seen IsActive's body.
#define FABLE_RETAIL_CPOOLEDRESOURCE_DEACTIVATE
#define FABLE_RETAIL_CPOOLEDRESOURCE_ISACTIVE_P50
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_FREE_P50
#include "libpk/CPooledResource.h"
#include "libpk/CSoundEventManager.h"

#pragma auto_inline(off)
long CPooledResource::IsActive()                                       // 0x00C265A0
{
    return m_state == 1;
}
void CPooledResource::Release(CSoundEventManager* manager)             // 0x00C265B0
{
    if (IsActive())
        Deactivate(manager);
    long handle = m_handle;
    if (handle >= 0)
        manager->m_pool.Free(handle);
}
void CPooledResource::EventStop(CSoundEventManager* manager)           // 0x00C265E0, slot 1 of 0x012B3FDC
{
    if (IsActive())
        Deactivate(manager);
}
void CPooledResource::EventRelease(CSoundEventManager* manager)        // 0x00C26630, slot 4 of 0x012B3FDC
{
    if (IsActive())
        Deactivate(manager);
}
