// Leaf: ??0CMemoryFile@@QAE@ABV0@@Z
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CMEMORYFILE
#define FABLE_RETAIL_MEMORY_FILE_LIFETIME_PASS33
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_STLP_COPY_GENERIC_INLINE
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_DISPATCH_PASS22
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CMemoryFile.h"

CMemoryFile::CMemoryFile(const CMemoryFile& other)
{
    AccessType = other.AccessType;
    Position = other.Position;
    Length = other.Length;
    Opened = other.Opened;
    Pathname = other.Pathname;
    std::copy(other.DataBuffer.begin(), other.DataBuffer.end(), std::back_inserter(DataBuffer));
}
