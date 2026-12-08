// CVertexBufferBase::Sizeof() const -- the buffer's memory footprint through the private virtual DoSizeof (slot 4)
// Leaf: ?Sizeof@CVertexBufferBase@@QBEKXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AC20D0, 5 bytes (16 with padding), thiscall: `mov eax,[ecx] ; jmp [eax+10h]`.
// Identity: Ego_r.pdb 0x00BD6DB0 + FableWin.pdb 0x03315000 ?Sizeof@CVertexBufferBase@@QBEKXZ (engine/CVertexBufferBase.h; DoSizeof is
//   slot 4 of the CVertexBufferWin32 vtable 0x0129BA20, 0x00A63140). Both PDBs put Lock / Unlock / IsBusy / Sizeof together (Ego_r
//   0x00BD6D80..0x00BD6DB0, FableWin 0x03314F90..0x03315000), as retail's 0x00AC20A0 / 0x00AC20B0 / 0x00AC20C0 / 0x00AC20D0. Every caller
//   holds a vertex buffer: C3DPrimitive2::Sizeof 0x00A90860, the COptimisedPrimitive release 0x00A95290, the sprite / weapon trail
//   renderers 0x00BCA950 / 0x00BCC800, the vertex-buffer pool 0x00BCA120 / 0x00BCA510, the resource manager 0x00BF32B0. The other
//   `jmp [eax+10h]` body in retail (0x00A18F00) is its own address (retail has no ICF), so no other name shares this one.
// Port (NFB13, acctB_b12b17): was a generated tail-call shape on a local CSlot4Owner_Retail (made-up ?func_00ac20d0@CSlot4Owner_Retail@@QAEXXZ);
//   now on engine/CVertexBufferBase.h with the existing opt-in FABLE_RETAIL_CVERTEXBUFFERBASE_ISBUSY_SIZEOF, as the Unlock row 0x00AC20B0.
#define FABLE_RETAIL_CVERTEXBUFFERBASE_ISBUSY_SIZEOF
#include "engine/CVertexBufferBase.h"

unsigned long CVertexBufferBase::Sizeof() const
{
    return DoSizeof();
}
