// PKCHandleBasedMemoryPool::MoveResource(void* resource, long handle, void* source, void* destination, unsigned long size) -- move an area's bytes when the libpk pool relocates it (memmove)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C28220, 27 bytes, thiscall, `ret 14h`.
// Identity: slot 0 of the libpk pool's vtable 0x012B4098 (no RTTI); Ego_r.pdb names the virtual
//   ?MoveResource@PKCHandleBasedMemoryPool@@MAEXPAXJ00K@Z (protected virtual, five arguments), and the engine's own
//   build at 0x00A02120 has the same body (`memmove(destination, source, size)`) calling the CRT directly where this
//   libpk copy calls through the __imp__memmove import (0x01440144).
// Layout: the libpk build of the pool differs from engine/CHandleBasedMemoryPool.h (free lists at +0x3C, a Dinkumware
//   handle vector at +0x43C; landed 0x00C28080 / 0x00C283C0), so the class is modelled locally; only the virtual is needed.
// Shape: three pushes, the import call and `add esp,0Ch`.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c28220 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?MoveResource@PKCHandleBasedMemoryPool@@UAEXPAXJ00K@Z
// Flags: /O2 /Oy /W3
// Descriptive: libpk handle pool. See PROOF.md.
#define FABLE_RETAIL_HANDLE_POOL_LIFETIME_PASS33
#define FABLE_RETAIL_LIBPK_EVENT_LISTS_PASS33
#define FABLE_RETAIL_CSTRING_BUILDERS
#include "rebuild_abi.h"
#include "libpk/PKCHandleBasedMemoryPool.h"
FABLE_STATIC_ASSERT(sizeof(PKCHandleBasedMemoryPool)==0x454);
FABLE_STATIC_ASSERT(offsetof(PKCHandleBasedMemoryPool,DefaultFailureHandler)==0x34);
FABLE_STATIC_ASSERT(offsetof(PKCHandleBasedMemoryPool,Handles)==0x43c);
FABLE_STATIC_ASSERT(offsetof(PKCHandleBasedMemoryPool,Name)==0x450);

extern "C" __declspec(dllimport) void* __cdecl memmove(void*,const void*,unsigned int);
void PKCHandleBasedMemoryPool::MoveResource(void*,long,void* from,void* to,unsigned long size)
{
    memmove(to,from,size);
}
