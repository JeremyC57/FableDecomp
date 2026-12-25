// CTCRandomAppearanceMorph::GetMeshesUsed(CMeshInfoVector& meshes) const -- report the meshes this appearance uses: the main graphic's mesh (primary) and the mesh of every part of the current morph set, all at the main graphic's render size
// Leaf: ?GetMeshesUsed@CTCRandomAppearanceMorph@@UBEXAAV?$vector@VCMeshInfo@NGraphicAppearance@@V?$allocator@VCMeshInfo@NGraphicAppearance@@@std@@@std@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members Object->Data are the header CCountedPointer's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00727C20, 214 bytes (`ret 4`). CTCRandomAppearanceMorph's CAGraphicAppearanceComponent vtable
//   0x01266520 slot 2 (catalog "CTCRandomAppearanceMorph::GetMeshesUsed"; PDB ?GetMeshesUsed@CTCRandomAppearanceMorph@@UBEXAAV?$vector@VCMeshInfo@NGraphicAppearance@@...@Z):
//   `this` is the component subobject at +0x0c (ParentThing is [ecx-8], PMeshMorphSet [ecx+4]).
// Callees: STLport vector<CMeshInfo>::_M_insert_overflow(pos, const T&, const __true_type&, 1, true) @ 0x007091A0.
// Layout: Ego_r.pdb NGraphicAppearance::CMeshInfo {Index, SizeX, PrimaryMesh:1} (12); CTCGraphicAppearance MainGraphic +0x44 (as
//   landed, CEngineGraphic BankIndex +0, RenderSizeX +8; pack(2), 14 bytes); CMeshMorphSet MeshParts {first, last, end} with
//   16-byte retail parts (MeshIndex +0).
// Tried: one named CMeshInfo reused (loads in the wrong order), the same with SizeX/flag/Index store order, constructor
//   temporaries (this source: everything but the copy schedule). Next: lane gap: copy scheduling of a 12-byte POD in placement new.
class CThing;
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CMESHINFO_CTOR
#include "stlport/fable_containers.h"
#include "engine/NGraphicAppearance_CMeshInfo.h"
typedef std::vector<NGraphicAppearance::CMeshInfo> CMeshInfoVector;   // form of landed 0x00706C90
#pragma pack(push, 2)
class CEngineGraphic { public:                                 // 14 bytes (PDB)
    unsigned long BankIndex;                            // +0x00
    float         AnimStep;                             // +0x04
    float         RenderSizeX;                          // +0x08
    bool          AdditiveAlpha;                        // +0x0c
    unsigned char Type;                                 // +0x0d
};
#pragma pack(pop)
struct CTCGraphicAppearance {
    unsigned char  _pad00[0x44];
    CEngineGraphic MainGraphic;                         // +0x44
};
class CThing {
public:
    unsigned char         _pad00[0x64];
    CTCGraphicAppearance* PTCGraphicAppearance;         // +0x64 (retail)
};
class CEngineTextureMorphSet { public: void* _M_start; void* _M_finish; void* _M_end_of_storage; };
class CTCAppearanceMorphBase { public:
    class CMeshMorphSet { public:
        class CMeshMorphSetParts { public:                     // 16 bytes in retail
            unsigned long          MeshIndex;           // +0x00
            CEngineTextureMorphSet TextureMorphs;       // +0x04
        };
        struct CPartArray {                             // CArray<CMeshMorphSetParts> {first, last, end}
            CMeshMorphSetParts* m_pFirst;
            CMeshMorphSetParts* m_pLast;
            CMeshMorphSetParts* m_pEnd;
        };
        CPartArray MeshParts;                           // +0x00
    };
};
class CTCBase { public:
    virtual void v00();
    CThing* ParentThing;                                // +0x04
    bool    ToBeRemoved;                                // +0x08
    bool    IsInGlobalUpdateTCs;                        // +0x09
};
namespace NGraphicAppearance {
    class CAGraphicAppearanceComponent { public:               // vtable 0x0125A170
        virtual void v00();
        virtual void v01();
        virtual void GetMeshesUsed(CMeshInfoVector& meshes) const;   // slot 2
    };
}
#include "engine/CCountedPointer.h"
class CTCRandomAppearanceMorph : public CTCBase, public NGraphicAppearance::CAGraphicAppearanceComponent { public:
    CCountedPointer<CTCAppearanceMorphBase::CMeshMorphSet> PMeshMorphSet;   // +0x10
    unsigned long     Seed;                             // +0x18
    virtual void GetMeshesUsed(CMeshInfoVector& meshes) const;
};

void CTCRandomAppearanceMorph::GetMeshesUsed(CMeshInfoVector& meshes) const
{
    const CEngineGraphic& graphic = ParentThing->PTCGraphicAppearance->MainGraphic;
    meshes.push_back(NGraphicAppearance::CMeshInfo(graphic.BankIndex, graphic.RenderSizeX, true));
    for (const CTCAppearanceMorphBase::CMeshMorphSet::CMeshMorphSetParts* part = PMeshMorphSet->MeshParts.m_pFirst;
         part != PMeshMorphSet->MeshParts.m_pLast; ++part)
        meshes.push_back(NGraphicAppearance::CMeshInfo(part->MeshIndex, graphic.RenderSizeX, true));
}
