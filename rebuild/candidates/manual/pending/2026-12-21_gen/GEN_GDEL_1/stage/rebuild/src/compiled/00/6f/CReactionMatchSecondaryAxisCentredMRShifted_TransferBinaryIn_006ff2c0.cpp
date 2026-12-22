// CReactionMatch_SecondaryAxisCentredMRShifted::TransferBinaryIn(CMemoryDataInputStream& stream) -- read the base reaction type, then the secondary axis and its six bound/shift floats
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006FF2C0, length 625 bytes (virtual; the mirror of the landed TransferBinaryOut 0x006FEBC0).
// Callees: CReactionMatch::TransferBinaryIn @ 0x006FEFB0 (the base override, called non-virtually; it reads ReactionType +4),
// CDataInputStream::ReadWithSrcChunkOverflow @ 0x00993CA0.
// Layout: engine/CReactionMatch_SecondaryAxisCentredMRShifted.h (PDB names): Axis +8 (EOpinion), CentreOnAxis +0xc,
// RadiusOnAxis +0x10, MShiftZero +0x14, MShiftWeight +0x18, RShiftZero +0x1c, RShiftWeight +0x20.
// Shape: one non-template __forceinline ReadValue(T&) per member (local + Read + store, as in the landed 0x006FFC30);
// the inlined CMemoryDataInputStream::Read of the landed CReactionMatch_MRPyramid::TransferBinaryIn 0x006FF810
// (64-bit position range check, chunk fast path, overflow reader); the inlined locals share the dead
// stream-argument slot (two named locals in the body take a second frame word, push ecx). The last read's fast path is tail-duplicated.
// Leaf: ?TransferBinaryIn@CReactionMatch_SecondaryAxisCentredMRShifted@@UAEXAAVCMemoryDataInputStream@@@Z
// Identity: slot 3 of the class's vftable (RTTI); Ego_r.pdb and FableWin.pdb have this spelling.
// Naming (GEN5, 2026-12-22, kit GEN_GDEL_1): the self was ?TransferBinaryIn@CReactionMatch_SecondaryAxisCentredMRShifted_TransferBinaryIn@@QAEXAAVCMemoryDataInputStream@@@Z.
#include "fable_compiler.h"
#define FABLE_RETAIL_CREACTIONMATCH_RETAIL_VIRTUALS
#define FABLE_RETAIL_CREACTIONMATCH_SECONDARYAXISCENTREDMRSHIFTED_CLASS
#include "engine/CReactionMatch_SecondaryAxisCentredMRShifted.h"

extern "C" void* __cdecl memcpy(void* dest, const void* src, unsigned int bytes);
#pragma intrinsic(memcpy)

class CDataInputStream { friend class CMemoryDataInputStream;
    void ReadWithSrcChunkOverflow(unsigned char* buffer, long size);   // 0x00993CA0 (private: Ego_r ?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z)
};
class CMemoryDataInputStream : public CDataInputStream { public:
    void* m_pVtable;                       // +0
    unsigned long m_position;              // +4
    long StreamSize;
    const unsigned char* m_pData;          // +0xC  current chunk read pointer
    long SourceChunkStreamPos;
    long m_remaining;                      // +0x14 bytes left in the current chunk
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
    FABLE_FORCEINLINE void ReadValue(float& out) { float value; Read(&value, sizeof(value)); out = value; }
    FABLE_FORCEINLINE void ReadValue(long& out) { long value; Read(&value, sizeof(value)); out = value; }
};

void CReactionMatch_SecondaryAxisCentredMRShifted::TransferBinaryIn(CMemoryDataInputStream& stream)
{
    CReactionMatch::TransferBinaryIn(stream);
    stream.ReadValue(reinterpret_cast<long&>(Axis));
    stream.ReadValue(CentreOnAxis);
    stream.ReadValue(RadiusOnAxis);
    stream.ReadValue(MShiftZero);
    stream.ReadValue(MShiftWeight);
    stream.ReadValue(RShiftZero);
    stream.ReadValue(RShiftWeight);
}