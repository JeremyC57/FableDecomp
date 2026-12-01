// CVertexBufferWin32::DoSizeof() const -- the buffer's memory footprint: its length plus the 56 bytes of the object's own bookkeeping
// Leaf: ?DoSizeof@CVertexBufferWin32@@EBEKXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A63140, 7 bytes (`mov eax,[ecx+8] ; add eax,38h ; ret`).
// Identity: slot 4 of ??_7CVertexBufferWin32@@6B@ 0x0129BA20; Ego_r.pdb / FableWin.pdb ?DoSizeof@CVertexBufferWin32@@EBEKXZ (private
//   virtual; CVertexBufferBase::Sizeof 0x00AC20D0 dispatches it). Length is CVertexBufferBase +0x08 (engine/CVertexBufferBase.h).
// wfn3 (2026-12-01): was the stand-in ?M@C00a63140@@QAEJXZ on a row-local 12-byte model.
#define FABLE_RETAIL_CVERTEXBUFFERWIN32
#include "engine/CVertexBufferWin32.h"

unsigned long CVertexBufferWin32::DoSizeof() const
{
    return Length + 56;
}
