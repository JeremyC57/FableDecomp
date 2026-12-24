// Leaf: ??0CMemoryAllocatorVariableSize@@QAE@PAXJ0JKKK@Z
// CMemoryAllocatorVariableSize::CMemoryAllocatorVariableSize(void*, long, void*, long, unsigned long, unsigned long, unsigned long) -- variable-size allocator ctor: base with the alignment, settings stored, empty chunk list/tree, optional permanent first chunk (caller block or fresh)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A65930, 144 bytes (padding included).
// Shape: CMemoryAllocatorBase(alignment) (0x00A65AD0); all members are initialisers in declaration
// order: VC7.1 stores the argument-valued ones (MinChunkSize/Flags/InternalFlags) before the vtable
// 0x0129DB1C and the zero ones (PFirstChunk/PTreeRoot, one shared zero register) after it; as body
// assignments the scheduling differs. The alignment globals (0x013D28D8 shift, 0x013D28D4 alignment)
// are refreshed in the body. With a non-zero
// initial size the first chunk is made from the caller's block (NewChunkDemandPaged 0x00A65830) or
// allocated (NewChunk 0x00A65720) and marked Permanent (+0x1c); the size is pushed once for both arms.
// The first argument is not read by this body.
#define FABLE_RETAIL_VT_CMEMORYALLOCATORVARIABLESIZE
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_ALLOCATE
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_CTOR
#define FABLE_RETAIL_CMEMORYALLOCATORBASE_CTOR
#define FABLE_RETAIL_CMEMORYALLOCATORBASE_OPERATOR_NEW
#define FABLE_RETAIL_CMEMORYALLOCATORBASE_OPERATOR_DELETE
#include "engine/CMemoryAllocatorVariableSize.h"

CMemoryAllocatorVariableSize::CMemoryAllocatorVariableSize(void* name, long minChunkSize, void* initialMemory, long initialSize,
                                                           unsigned long alignment, unsigned long flags, unsigned long internalFlags)
    : CMemoryAllocatorBase(alignment)
    , PFirstChunk(0)
    , MinChunkSize(minChunkSize)
    , Flags(flags)
    , InternalFlags(internalFlags)
    , PTreeRoot(0)
{
    SetCurrentAlignment();
    if (initialSize != 0) {
        if (initialMemory != 0)
            NewChunkDemandPaged(initialMemory, initialSize)->Permanent = true;
        else
            NewChunk(initialSize)->Permanent = true;
    }
}