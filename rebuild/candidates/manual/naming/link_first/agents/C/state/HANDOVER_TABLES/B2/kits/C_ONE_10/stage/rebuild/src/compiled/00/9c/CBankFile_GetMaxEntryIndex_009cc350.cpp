// CBankFile::GetMaxEntryIndex() const -- the highest live entry index, -1 when there is none
// Leaf: ?GetMaxEntryIndex@CBankFile@@QBEJXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009CC350.
// Callees: CPackedUIntArray::operator[] @ 0x00A629F0 (through the expanded EntryExists, 0x009CC190).
// Shape: walks down from Size-1 (signed: the `dec ; js` is the rotated `i >= 0` entry test); the 12-byte record offset is strength-reduced alongside the index
// and the packed branch folds `!= 0` into `setne al`.
#define FABLE_RETAIL_CBANKFILE_UPDATE_PASS27
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_FILENAMEINDICES
#define FABLE_RETAIL_CBANKFILE_ENTRY_VALIDITY_PASS33
#define FABLE_RETAIL_CBANKFILE_GETMAXENTRYINDEX_ONE
#define FABLE_RETAIL_CBANKFILE_PACKRUNTIMEDATA
#define FABLE_RETAIL_CBANKFILE_ENTRYDATA_INLINE
#define FABLE_RETAIL_CBANKFILE_TOTALDATASIZE_ONE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "engine/CBankFile.h"

// 0x009CC190, its own row; same source file (lib_bank_file.cpp 274-284), expanded in the function below.
bool CBankFile::EntryExists(unsigned long index) const
{
    if (!index || index >= Size)
        return false;
    if (PackedValid.GetSize())
        return PackedValid[index-1] != 0;
    return RuntimeData[index].Valid;
}

long CBankFile::GetMaxEntryIndex() const
{
    long index;
    for (index = Size - 1; index >= 0; --index) {
        if (EntryExists(index))
            break;
    }
    return index;
}

// 0x009CC450, its own row; same source file, EntryExists expanded.
unsigned long CBankFile::GetTotalDataSize() const
{
    unsigned long total = 0;
    for (unsigned long index = 0; index < Size; ++index)
        if (EntryExists(index))
            total += GetEntryDataSize(index);
    return total;
}
