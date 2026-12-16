// CReactionMatch_AsymmetricPyramid::TransferBinaryIn(CMemoryDataInputStream& stream) -- read the base reaction type, then the two axis opinion types and the six centre/radius floats
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006FF540, length 683 bytes (virtual; the mirror of the landed TransferBinaryOut 0x006FEC30).
// Callees: CReactionMatch::TransferBinaryIn @ 0x006FEFB0 (the base override, called non-virtually; it reads ReactionType +4),
// CDataInputStream::ReadWithSrcChunkOverflow @ 0x00993CA0.
// Layout: engine/CReactionMatch_AsymmetricPyramid.h (PDB names): XAxisOpinionType +8, YAxisOpinionType +0xc (EOpinion),
// XCentre +0x10, NegInvXRadius +0x14, PosInvXRadius +0x18, YCentre +0x1c, NegInvYRadius +0x20, PosInvYRadius +0x24.
// Shape: one non-template __forceinline ReadValue(T&) per member (local + Read + store, as in the landed 0x006FFC30);
// the inlined CMemoryDataInputStream::Read of the landed CReactionMatch_MRPyramid::TransferBinaryIn 0x006FF810
// (64-bit position range check, chunk fast path, overflow reader); the inlined locals share the dead
// stream-argument slot (two named locals in the body take a second frame word, push ecx). The last read's fast path is tail-duplicated.
// Leaf: ?TransferBinaryIn@CReactionMatch_AsymmetricPyramid@@UAEXAAVCMemoryDataInputStream@@@Z
#include "fable_compiler.h"
// Naming (P4A_E3A, E3 pilot): the self moves onto the RTTI class: ?TransferBinaryIn@CReactionMatch_AsymmetricPyramid@@UAEXAAVCMemoryDataInputStream@@@Z
//   (slot 3 of 0x0125B718; retail RTTI .?AVCReactionMatch_AsymmetricPyramid@@; Ego_r + FableWin name sets), the virtual of
//   engine/CReactionMatch_AsymmetricPyramid.h under FABLE_RETAIL_CREACTIONMATCH_ASYMMETRICPYRAMID_CLASS (was the row-local subclass
//   CReactionMatch_AsymmetricPyramid_TransferBinaryIn of the flat layout, self
//   ?TransferBinaryIn@CReactionMatch_AsymmetricPyramid_TransferBinaryIn@@QAEXAAVCMemoryDataInputStream@@@Z, and a row-local CReactionMatch
//   declaring the base override). The base call is the header class's CReactionMatch::TransferBinaryIn (0x006FEFB0, same spelling).
#define FABLE_RETAIL_CREACTIONMATCH_ASYMMETRICPYRAMID_CLASS
#include "engine/CReactionMatch_AsymmetricPyramid.h"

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

// Naming (NF443 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x006FEFB0 ?TransferBinaryIn@CReactionMatch@@UAEXAAVCMemoryDataInputStream@@@Z (was ?TransferBinaryIn@CReactionMatch_TransferBinaryIn@@QAEXAAVCMemoryDataInputStream@@@Z)
void CReactionMatch_AsymmetricPyramid::TransferBinaryIn(CMemoryDataInputStream& stream)
{
    CReactionMatch::TransferBinaryIn(stream);
    stream.ReadValue(*(long*)&XAxisOpinionType);
    stream.ReadValue(*(long*)&YAxisOpinionType);
    stream.ReadValue(XCentre);
    stream.ReadValue(NegInvXRadius);
    stream.ReadValue(PosInvXRadius);
    stream.ReadValue(YCentre);
    stream.ReadValue(NegInvYRadius);
    stream.ReadValue(PosInvYRadius);
}
