// NHitLocations::CPhysicalPrimitiveCylinder::TransferBinaryIn(CMemoryDataInputStream& stream) -- read the base name, then Radius and Height (two inlined 4-byte stream reads)
// Leaf: ?TransferBinaryIn@CPhysicalPrimitiveCylinder@
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008156A0, 203 bytes (+5 int3 padding).
// Name: FableWin.pdb ?TransferBinaryIn@CPhysicalPrimitiveCylinder@NHitLocations@@UAEXAAVCMemoryDataInputStream@@@Z;
// slot 5 of the vtable 0x0125BA4C (rtti-vtables.tsv; slot 5 of the sphere is the landed TransferBinaryIn 0x00815620).
// Callees: CDefString::TransferBinaryIn(CMemoryDataInputStream*) @ 0x0044FC00 (on BaseName),
// CDataInputStream::ReadWithSrcChunkOverflow @ 0x00993CA0.
// Layout: Ego_r.pdb CPhysicalPrimitiveCylinder {vptr, CDefString BaseName +4, float Radius +8, float Height +0xC};
// the stream model is the landed sphere sibling's (position +4, chunk pointer +0xC, remaining +0x14).
// Shape: the sphere sibling's body with a second float: each inlined CMemoryDataInputStream::Read(&v, 4)
// (64-bit position range check, chunk copy or overflow read) fills ONE float local (shared by both reads; two locals give a second
// frame slot, `push ecx`) homed in the dead
// stream-argument slot, then the member is stored; the second read's member store is duplicated
// into both exits. `ret 4`.
#include "fable_compiler.h"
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
};

// Naming (NF438 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x0044FC00 ?TransferBinaryIn@CDefString@@QAEXAAVCDataInputStream@@@Z (was ?TransferBinaryIn@CDefString@@QAEXPAVCMemoryDataInputStream@@@Z)
class CDefString { public:
    long TablePos;
    void TransferBinaryIn(CDataInputStream&);   // 0x0044FC00
};

// NF484 class port (2026-11-28, route B-nobase / R483-1): the base is the shared NHitLocations::CPhysicalPrimitiveBase (its engine header under the landed
// define block below, copied from the landed includer 00/81/NHitLocationsCPhysicalPrimitiveMesh_GetClosestPointToPos2D_00814bc0.cpp). CPhysicalPrimitiveCylinder stays the row's local retail-offset model, now derived
// from it; the fields it modelled for the base's bytes (+0 .. sizeof(base)) are dropped, so its override is virtual (the
// Ego_r / FableWin U spelling of the self).
#include "engine/NHitLocations_CPhysicalPrimitiveBase.h"

namespace NHitLocations {

struct CPhysicalPrimitiveCylinder : public NHitLocations::CPhysicalPrimitiveBase  {
    CDefString BaseName;                           // +0x04
    float      Radius;                             // +0x08
    float      Height;                             // +0x0C
    void TransferBinaryIn(CMemoryDataInputStream& stream);
};

void CPhysicalPrimitiveCylinder::TransferBinaryIn(CMemoryDataInputStream& stream)
{
    BaseName.TransferBinaryIn(*reinterpret_cast<CDataInputStream*>(&stream));
    float value;
    stream.Read(&value, sizeof(value));
    Radius = value;
    stream.Read(&value, sizeof(value));
    Height = value;
}

} // namespace NHitLocations