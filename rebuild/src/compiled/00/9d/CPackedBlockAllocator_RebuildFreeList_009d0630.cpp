// CBankFile::InitBlockOrder() -- when the block order is empty, collect the live entries that have data and sort them by their data offset
// Leaf: ?InitBlockOrder@CBankFile@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D0630, length 192 bytes (manifest label correct).
#include "fable_compiler.h"
#define FABLE_RETAIL_CBANKFILE_FILENAMEINDICES
#define FABLE_RETAIL_CBANKFILE_PACKRUNTIMEDATA
#define FABLE_RETAIL_CBANKFILE_ENTRYDATA_INLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBANKFILE_MEMBER_TYPES
#define FABLE_RETAIL_CBANKFILE_BLOCKORDER_ONE
#define FABLE_RETAIL_CBANKFILE_COMPAREDATAOFFSET_ONE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CTHREADEDFILE_ULONG_OVERFLOW_PASS30
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#define FABLE_RETAIL_STLP_SORT_FINAL_INSERTION_OUTOFLINE
#include "engine/CArray.h"
#include "engine/CCountedPointer.h"
#include "engine/CBankFile.h"

void CBankFile::InitBlockOrder()
{
    if (BlockOrder.empty()) {
        for (unsigned long i = 0; i < Size; ++i) {
            CRuntimeData& entry = RuntimeData[i];
            if (entry.Valid && entry.DataSize > 0)
                BlockOrder.push_back(i);
        }
        std::sort(BlockOrder.begin(), BlockOrder.end(), CompareDataOffset(*this));
    }
}
