// NParticleEngine::CPSCSplineBase::CSplinePosParamData::ReadBinary(CDataInputStream& in) -- read MaintainSplineShape, the parameter count, size SplinePosParam and read one unsigned long per entry
// Leaf: ?ReadBinary@CSplinePosParamData@CPSCSplineBase@NParticleEngine@@QAEXAAVCDataInputStream@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B21C90, length 313 bytes (`ret 4`).
// Callees: CDataInputStream::ReadWithSrcChunkOverflow @ 0x00993CA0; CArray<unsigned long>::resize(n, const unsigned long&)
// @ 0x00464931 (manifest label "push_back" is wrong; landed family shape, see the ctor 0x00B21A00).
// Layout (PDB CSplinePosParamData, retail-sized, as in the landed ctor 0x00B21A00): Spline +0x4, MaintainSplineShape +0x8,
// SplinePosParam +0xC (retail three-pointer CArray).
// Shape: the twin of the landed CMirroredTextureHighlightsChunk::ReadFromFile 0x00AC5080 preceded by an inlined by-value
// ReadBool() (`test bl,bl ; setne cl`): the count in ebx, `resize(count, 0)` with the zero temporary in the dead
// stream-argument slot, then a loop of inlined ReadULong() reads stored through `*(begin() + i)`; the array address is
// kept in the `push ecx` frame word.
// NF48 (round 7): CArray<unsigned long> is the shared engine/CArray.h (a public STLport 4.6.2 std::vector<unsigned long>,
// a local begin/end/capacity model before); resize(n, const unsigned long&) is vector<unsigned long>::resize 0x00464931
// (?resize@?$vector@KV?$allocator@K@std@@@std@@QAEXIABK@Z), kept out of line by FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE.
#define FABLE_RETAIL_NPARTICLEENGINE_CPSCSPLINEBASE_CSPLINEPOSPARAMDATA_READBINARY_ONE
#define FABLE_RETAIL_CPSCSPLINEBASE_MEMBERS
#define FABLE_RETAIL_CPSCSPLINEBASE_PASS23
#define FABLE_RETAIL_CPSCSPLINEBASE_SERIAL_PASS29
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY   // only declared here: vector::resize 0x00464931
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#include "engine/CArray.h"
#include "fable_compiler.h"
extern "C" void* __cdecl memcpy(void* dest, const void* src, unsigned int bytes);
#pragma intrinsic(memcpy)

// CDataInputStream (retail CMemoryDataInputStream layout, as in the landed 0x00701990 / 0x00AC5080):
// +4 read position, +0xC current chunk read pointer, +0x14 bytes left in the chunk.
class CDataInputStream { public:
    void* m_pVtable;                       // +0
    unsigned long m_position;              // +4
    long StreamSize;
    const unsigned char* m_pData;          // +0xC
    long SourceChunkStreamPos;
    long m_remaining;                      // +0x14
    static FABLE_FORCEINLINE bool IsValidPosition(__int64 position) { return position >= 0 && position <= 0x7fffffff; }
    FABLE_FORCEINLINE void Read(void* buffer, long size)
    {
        __int64 newPosition = (__int64)(m_position + size);
        if (!IsValidPosition(newPosition))
            return;
        if (m_remaining >= size) {
            memcpy(buffer, m_pData, size);
            m_pData += size;
            m_remaining -= size;
            m_position += size;
        }
        else
            ReadWithSrcChunkOverflow((unsigned char*)buffer, size);
    }
    FABLE_FORCEINLINE unsigned long ReadULong() { unsigned long value; Read(&value, sizeof(value)); return value; }
    FABLE_FORCEINLINE bool ReadBool() { unsigned char value; Read(&value, sizeof(value)); return value != 0; }
private:
    void ReadWithSrcChunkOverflow(unsigned char*, long);   // 0x00993CA0
};


struct CParticleSystem;
class CCardinalSpline;

#include "engine/CPSCSplineBase.h"
namespace NParticleEngine {
}

void NParticleEngine::CPSCSplineBase::CSplinePosParamData::ReadBinary(CDataInputStream& in)
{
    MaintainSplineShape = in.ReadBool();
    unsigned long count = in.ReadULong();
    SplinePosParam.resize(count, 0);
    for (unsigned long i = 0; i < count; ++i)
        SplinePosParam[i] = in.ReadULong();
}