// CMemoryFile::CMemoryFile(const CMemoryFile&) -- copy constructor: copy the access settings, position, length, open flag and pathname, then append the
//   other buffer's bytes
// Leaf: ??0CMemoryFile@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009E99C0, 112 bytes (padding included).
// Callees: CBaseClassNonCopyable() 0x0099A2F0, CWideString() 0x0099AED0, CWideString::operator= 0x0099B7D0, std::__copy into the back inserter 0x009E9900.
// Shape: class table 0x0122E0FC; the DataBuffer starts empty (three zero stores from one register); std::copy(begin, end, back_inserter(DataBuffer)) with
//   the generic dispatch inline and __copy out of line. Model: the shared engine/CMemoryFile.h.
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CMEMORYFILE
#define FABLE_RETAIL_MEMFILE_CONSTRUCTORS_PASS33
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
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
