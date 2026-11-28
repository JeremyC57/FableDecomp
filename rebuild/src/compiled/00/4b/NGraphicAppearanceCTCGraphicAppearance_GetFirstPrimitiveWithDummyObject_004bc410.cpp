// NGraphicAppearance::CTCGraphicAppearance::GetFirstPrimitiveWithDummyObject(const CCharString& name) const -- the first mesh primitive whose mesh carries the named dummy object, or 0
// Leaf: GetFirstPrimitiveWithDummyObject
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004BC410, length 224 bytes (+ int3 padding). __fastcall, `ret 4`.
//         Ego_r.pdb `?GetFirstPrimitiveWithDummyObject@CTCGraphicAppearance@NGraphicAppearance@@QBEPBVCPrimitive@2@ABVCCharString@@@Z`.
// Callees: Calc @ 0x004014A0 (`__fastcall(0, chars, length)` CRC of the name; the empty literal 0x0129AAF4 for a
//          null string), the mesh bank's GetMeshInfo @ 0x00A24270 on g_pMeshDataBank @ 0x013B8A04,
//          C3DMeshInfo::GetMeshStats() const @ 0x00A25530 (counted pointer by hidden pointer into an 8-byte frame
//          temporary), C3DMeshStats::HasDummyObject(unsigned long) const @ 0x00A2EA60, operator delete @ 0x00BFE9BC.
// Layout: retail CTCGraphicAppearance Primitives +0x38 (STLport list: sentinel node pointer; PDB +0x40, the two
//         maps ahead are 12-byte retail maps); CPrimitive (PDB, 0x10): Type +0, PrimitiveHandle +4, BankIndex +0xC.
// Shape: the bank's mesh info is a named local fetched before the hidden-return temporary; mesh primitives only (types 1 and 2) with a bank index; the counted temporary is released inline after the
//        query (count decremented in place, block re-read from the frame, both words zeroed) before the result test.
void __cdecl operator delete(void* p);                      // 0x00BFE9BC

class CCharStringData { public:
    char*         m_pData;                                  // +0
    unsigned long m_length;                                 // +4
};
class CCharString { public:
    CCharStringData* m_pStringData;
    unsigned long GetLength() const { return m_pStringData == 0 ? 0 : m_pStringData->m_length; }
    const char* GetPString() const { return m_pStringData == 0 ? "" : m_pStringData->m_pData; }
};
class CCRC {
public:
    static unsigned long __fastcall Calc(unsigned long, const void*, unsigned long);   // 0x004014A0
};   // 0x004014A0: CRC

#include "engine/CCountedPointer.h"

class C3DMeshStats { public:
    bool HasDummyObject(unsigned long key) const;           // 0x00A2EA60
};
class C3DMeshInfo { public:
    CCountedPointer<const C3DMeshStats> GetMeshStats() const;   // 0x00A25530
};
class CMeshDataBank { public:
    const C3DMeshInfo* PeekMesh(unsigned long index) const;             // 0x00A24270 NF35: Ego_r + FableWin ?PeekMesh@CMeshDataBank@@QBEPBVC3DMeshInfo@@K@Z (was GetMeshInfo)
};
                      // 0x013B8A04

class CEnginePrimitiveHandle { public:
    long  m_header;
    void* Data;
};

namespace NGraphicAppearance {

enum EPrimitiveType { PRIMITIVE_TYPE_0, PRIMITIVE_TYPE_MESH_1, PRIMITIVE_TYPE_MESH_2 };

class CPrimitive { public:
    EPrimitiveType         Type;                            // +0x0
    CEnginePrimitiveHandle PrimitiveHandle;                 // +0x4
    long                   BankIndex;                       // +0xC
};

struct CPrimitiveListNode {
    CPrimitiveListNode* _M_next;
    CPrimitiveListNode* _M_prev;
    CPrimitive          _M_data;
};

// Naming (NF481 gen): 0x013B8A04 ?PMeshBank@CTCGraphicAppearance@NGraphicAppearance@@1PAVCMeshDataBank@@A (was ?g_pMeshDataBank@@3PAVCMeshDataBank@@A, DATA)
class CTCGraphicAppearance { public:
    unsigned char       _pad00[0x38];
    CPrimitiveListNode* Primitives;                         // +0x38 STLport list<CPrimitive> (sentinel)
    const CPrimitive* GetFirstPrimitiveWithDummyObject(const CCharString& name) const;
protected: static CMeshDataBank * PMeshBank;  /* NF481: PDB member added to the row's model */ };

const CPrimitive* CTCGraphicAppearance::GetFirstPrimitiveWithDummyObject(const CCharString& name) const
{
    unsigned long key = CCRC::Calc(0, name.GetPString(), name.GetLength());
    for (CPrimitiveListNode* node = Primitives->_M_next; node != Primitives; node = node->_M_next) {
        const CPrimitive& primitive = node->_M_data;
        if ((primitive.Type == PRIMITIVE_TYPE_MESH_1 || primitive.Type == PRIMITIVE_TYPE_MESH_2) && primitive.BankIndex != 0) {
            const C3DMeshInfo* meshInfo = NGraphicAppearance::CTCGraphicAppearance::PMeshBank->PeekMesh(primitive.BankIndex);
            if (meshInfo->GetMeshStats()->HasDummyObject(key))
                return &primitive;
        }
    }
    return 0;
}

}