// CBaseInputPin::GetAllocatorRequirements(ALLOCATOR_PROPERTIES* pProps) -- strmbase amfilter.cpp: no requirements, E_NOTIMPL
// Leaf: ?GetAllocatorRequirements@CBaseInputPin@@UAGJPAU_AllocatorProperties@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CA8EC0, 8 bytes, STDMETHODIMP: `this` on the stack, `ret 8`.
// Name: slot 5 of CRendererInputPin's IMemInputPin table 0x012BF388, its only reference; strmif.h and the vendor object renbase.obj have it there.
// Layout: engine/CRendererInputPin.h.
#include "engine/CRendererInputPin.h"

long __stdcall CBaseInputPin::GetAllocatorRequirements(_AllocatorProperties*)
{
    return (long)0x80004001L;                   // E_NOTIMPL
}
