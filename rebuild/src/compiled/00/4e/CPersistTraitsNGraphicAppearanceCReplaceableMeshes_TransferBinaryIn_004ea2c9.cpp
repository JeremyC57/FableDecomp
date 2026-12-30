// CPersistTraits<NGraphicAppearance::CReplaceableMeshes>::TransferBinaryIn(CDataInputStream*, CReplaceableMeshes*) -- read the mesh-graphic count, resize the vector, then read the raw CEngineGraphic block
// Leaf: ?TransferBinaryIn@?$CPersistTraits@VCReplaceableMeshes@NGraphicAppearance@@@@QAEXAAVCMemoryDataInputStream@@AAVCReplaceableMeshes@NGraphicAppearance@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EA2C9, 207 bytes, `ret 8` (__fastcall on the traits; called from the
//   replaceable-mesh transfer helper 0x004EA21E with the 12-byte traits in ecx; the write twin is 0x004EA26B).
// Callees: CDataInputStream::ReadWithSrcChunkOverflow @ 0x00993CA0 (the inline Read's slow path, x2),
//   vector<CEngineGraphic>::resize(unsigned long) @ 0x004EA398 (the default-value overload).
// Layout: engine/CDataInputStream.h; PDB CReplaceableMeshes = { CArray<CEngineGraphic> Vector } (retail STLport vector,
//   12 bytes); CEngineGraphic is packed to 0x0E bytes in retail (PDB sizeof 14). Local model with the PDB names.
// Shape: the WoundMorphs read idiom (landed 0x00757990): count read into the dead stream-argument slot, resize, data =
//   `size() > 0 ? first : (void*)&vector`, `if (bytes > 0)` Read(data, bytes); the inline Read tests
//   `size <= remaining` (`cmp edx,[ebx+14h] ; jg`) and copies with the intrinsic memcpy (rep movsd / rep movsb).
//   Size-optimised TU: #pragma optimize("s", on) (ebp frame).
#include "fable_compiler.h"
#pragma optimize("s", on)
#define FABLE_CDATAINPUTSTREAM_FRIEND struct CDataInputStreamReader   // reaches the private CDataInputStream::ReadWithSrcChunkOverflow (0x00993CA0)
#include "engine/CDataInputStream.h"
extern "C" void* __cdecl memcpy(void* dest, const void* src, unsigned int bytes);
#pragma intrinsic(memcpy)

struct CDataInputStreamReader : CDataInputStream {
    static FABLE_FORCEINLINE bool IsValidPosition(__int64 position) { return position >= 0 && position <= 0x7fffffff; }
    FABLE_FORCEINLINE void Read(void* buffer, long size)
    {
        __int64 newPosition = (__int64)(StreamPos + size);
        if (!IsValidPosition(newPosition))
            return;
        if (size <= SourceChunkBytesRemaining) {
            memcpy(buffer, CurrentSourcePtr, size);
            CurrentSourcePtr = (unsigned char*)CurrentSourcePtr + size;
            SourceChunkBytesRemaining -= size;
            StreamPos += size;
        }
        else
            ReadWithSrcChunkOverflow((unsigned char*)buffer, size);
    }
};

#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL   // 0x004EA398
#include "stlport/fable_containers.h"
#include "engine/CEngineGraphic.h"

namespace NGraphicAppearance {
class CReplaceableMeshes { public:
    std::vector<CEngineGraphic, std::allocator<CEngineGraphic> > Vector;  // +0x00
};
}

class CMemoryDataInputStream;
template<class T> struct CPersistTraits;
template<> struct CPersistTraits<NGraphicAppearance::CReplaceableMeshes> {
    void TransferBinaryIn(CMemoryDataInputStream& stream, NGraphicAppearance::CReplaceableMeshes& value);
};

void CPersistTraits<NGraphicAppearance::CReplaceableMeshes>::TransferBinaryIn(CMemoryDataInputStream& stream, NGraphicAppearance::CReplaceableMeshes& value)
{
    CDataInputStreamReader* in = (CDataInputStreamReader*)&stream;
    unsigned long count;
    in->Read(&count, sizeof(count));
    value.Vector.resize(count);
    CEngineGraphic* data = value.Vector.size() > 0 ? &value.Vector[0] : (CEngineGraphic*)&value.Vector;
    long bytes = value.Vector.size() * sizeof(CEngineGraphic);
    if (bytes > 0)
        in->Read(data, bytes);
}