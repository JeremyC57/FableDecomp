// CCompressorZlib::InternalCompress(const void*, unsigned long, CArray<unsigned char>&) -- compress into an array that fits
// Leaf: ?InternalCompress@CCompressorZlib@@QAEKPBXKAAV?$CArray@E@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3ADD0. Name: FableWin.pdb and Ego_r.pdb.
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CARRAY_DEALLOCATEUNUSEDMEMORY
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_CCOMPRESSORZLIB
#define FABLE_RETAIL_CCOMPRESSORZLIB_COMPRESS_ARRAY
#define FABLE_RETAIL_CCOMPRESSORZLIB_NATIVE_BUFFER_PASS27
#include "stlport/fable_containers.h"
#include "engine/CArray.h"
#include "engine/CCompressorZlib.h"
unsigned long CCompressorZlib::InternalCompress(const void* src, unsigned long src_size, CArray<unsigned char>& dst)
{
    unsigned __int64 bound = (unsigned __int64)src_size / 100 + src_size + 16;
    if (bound > 0xFFFFFFFF)
        return 0;
    dst.resize(src_size / 100 + src_size + 16, 0);
    unsigned long produced = InternalCompress(src, src_size, dst.size() ? &dst[0] : (unsigned char*)&dst, dst.size());
    dst.resize(produced, 0);
    dst.DeallocateUnusedMemory();
    return produced;
}
