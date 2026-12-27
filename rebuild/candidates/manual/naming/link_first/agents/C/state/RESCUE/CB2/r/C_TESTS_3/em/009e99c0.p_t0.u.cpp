// CMemoryFile::CMemoryFile(const CMemoryFile&) -- copy constructor: copy the access settings, position, length, open flag and pathname, then append the other buffer's bytes
// Leaf: ??0CMemoryFile@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E99C0, 112 bytes (padding included).
// Shape: CBaseClassNonCopyable ctor (0x0099A2F0), vtable 0x0122E0FC, the STLport vector<unsigned char>
// DataBuffer (+0x10) default-constructed inline (three zero stores from one register) and the
// CWideString Pathname (+0x20) out of line (0x0099AED0); the body copies AccessType/Position/Length/
// Opened, assigns the pathname (0x0099B7D0) and appends the other buffer with
// std::copy(begin, end, back_inserter(DataBuffer)) whose inlined body calls the SGI
// __copy(first, last, result, random_access_iterator_tag(), (ptrdiff_t*)0) (0x009E9900, __fastcall with
// the hidden result in ecx; the result and the empty tag share the dead `other` argument slot).
// Model: engine/CMemoryFile.h on engine/CAFile.h; std::copy, back_inserter and the vector from stlport/fable_containers.h.
extern "C" int __cdecl _purecall();
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CMEMORYFILE
#define FABLE_RETAIL_MEMFILE_CONSTRUCTORS_PASS33
#define FABLE_RETAIL_MEMFILE_COPY_PASS33
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_COPY_GENERIC_INLINE
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_DISPATCH_PASS22
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "engine/CMemoryFile.h"

CMemoryFile::CMemoryFile(const CMemoryFile& other)
{
    _purecall();
    AccessType = other.AccessType;
    Position = other.Position;
    Length = other.Length;
    Opened = other.Opened;
    Pathname = other.Pathname;
    std::copy(other.DataBuffer.begin(), other.DataBuffer.end(), std::back_inserter(DataBuffer));
}
