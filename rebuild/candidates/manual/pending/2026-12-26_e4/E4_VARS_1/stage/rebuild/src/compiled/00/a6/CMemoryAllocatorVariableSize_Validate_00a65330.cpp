// CMemoryAllocatorVariableSize::Validate() -- publish the alignment to the class statics, then for every area of every chunk (+0xc1c, next at +0x20; areas from +0x30, next at +0) ask the global allocator (0x013CAA90, 0x009F1F40) to check the payload (header + the aligned header size, both re-read from the globals each time)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A65330, length 96 bytes.
// Leaf: ?Validate@CMemoryAllocatorVariableSize@@UAEXXZ
// Callees: 0x009F1F40 (thiscall on the global allocator). Shape: the aligned header size recomputed from the two GLOBALS inside the loop (the call may change them), the chunk in edi, the area in esi, `ret`.
// Naming (NF161, 2026-11-20, q4196): the global allocator 0x013CAA90 is the protected static ?PMemoryAllocator@CMemoryAllocator@@1PAV1@A
//   (Ego_r.pdb / FableWin.pdb / Ego_d.pdb), reached through the public inline ?Get@CMemoryAllocator@@SIPAV1@XZ (FableWin.pdb / Ego_d.pdb) of
//   the shared engine/CMemoryAllocator.h; the empty check 0x009F1F40 is ?InternalValidateArea@CMemoryAllocator@@QAEXPAX@Z (Ego_r.pdb / FableWin.pdb, public; Ego_r donor order
//   GetNoAllocations / SetCurrentTrackingID / GetCurrentTrackingID / InternalValidateArea / InternalValidate = retail 0x009F1F10 / 1F20 / 1F30 /
//   1F40 / 1F50 by body). Was ?ValidateBlock@CMemoryAllocator_00a65330@@QAEXPAX@Z on ?g_pGlobalAllocator_013caa90@@3PAUCMemoryAllocator_00a65330@@A.
// Naming (ED4, 2026-12-26): 0x013D28D8 / 0x013D28D4 are the protected statics ?CurrentAlignmentShift@CMemoryAllocatorBase@@1KA and
//   ?CurrentAlignment@CMemoryAllocatorBase@@1KA (Ego_r.pdb, FableWin.pdb), stored by the inline SetCurrentAlignment of
//   engine/CMemoryAllocatorBase.h. The row uses the shared class.
#define FABLE_RETAIL_VT_CMEMORYALLOCATORVARIABLESIZE
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_ALLOCATE
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE
#define FABLE_RETAIL_CMEMORYALLOCATOR_INTERNALVALIDATEAREA
#include "rebuild_abi.h"
#include "engine/CMemoryAllocator.h"   // NF161 (q4196): was the stand-in CMemoryAllocator_00a65330 + extern g_pGlobalAllocator_013caa90
#include "engine/CMemoryAllocatorVariableSize.h"

void CMemoryAllocatorVariableSize::Validate()
{
    SetCurrentAlignment();
    for (CMemoryAreaChunk* chunk = PFirstChunk; chunk; chunk = chunk->PNextChunk) {
        for (CMemoryArea* area = chunk->PFirstAllocatedArea; area; area = area->PNextArea)
            CMemoryAllocator::Get()->InternalValidateArea(area->GetDataStart());
    }
}
