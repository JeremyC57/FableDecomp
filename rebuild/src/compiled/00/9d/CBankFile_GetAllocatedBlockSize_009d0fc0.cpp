// CBankFile::GetAllocatedBlockSize(unsigned long index) -- the file space an entry owns: from its offset up to the next block in offset order, or its data size when it is the last block (0 for an entry without data)
// Leaf: ?GetAllocatedBlockSize@CBankFile@@AAEKK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D0FC0, length 196 bytes (+12 int3), ret 4.
// Callees: CBankFile::InitBlockOrder @ 0x009D0630, CPackedUIntArray::operator[] @ 0x00A629F0 (inline
// GetEntryDataOffset / GetEntryDataSize, as the landed 0x009CC270 / 0x009CC240).
// Shape: the entry offset is homed in the index-argument slot (index stays in edi); `found` is an int register flag (`mov ebx,1`;
// a bool gives `bl`) set when the walk passes the entry; each block index is read once into a local before the `found` test, and
// the next block's offset minus ours replaces the size with a `break` to the single `return size` (the size stays in ebp).
// Layout: the landed retail CBankFile model (0x009CC240) plus BlockOrder +0xe0.
#define FABLE_RETAIL_CBANKFILE_FILENAMEINDICES
#define FABLE_RETAIL_CBANKFILE_PACKRUNTIMEDATA
#define FABLE_RETAIL_CBANKFILE_ENTRYDATA_INLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBANKFILE_MEMBER_TYPES
#define FABLE_RETAIL_CBANKFILE_BLOCKORDER_ONE
#include "engine/CArray.h"
#include "engine/CCountedPointer.h"
#include "engine/CBankFile.h"

unsigned long CBankFile::GetAllocatedBlockSize(unsigned long index)
{
    unsigned long offset = GetEntryDataOffset(index);
    if (offset == 0)
        return 0;
    InitBlockOrder();
    int found = 0;
    unsigned long size = GetEntryDataSize(index);
    for (unsigned long* it = BlockOrder.begin(); it != BlockOrder.end(); ++it) {
        unsigned long entry = *it;
        if (found) {
            size = GetEntryDataOffset(entry) - offset;
            break;
        }
        if (entry == index)
            found = 1;
    }
    return size;
}
