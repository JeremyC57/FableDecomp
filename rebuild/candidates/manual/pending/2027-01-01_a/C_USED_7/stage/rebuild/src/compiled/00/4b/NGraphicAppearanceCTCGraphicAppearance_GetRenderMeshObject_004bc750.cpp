// NGraphicAppearance::CTCGraphicAppearance::GetRenderMeshObject(C3DMeshObject& out, const C3DVector& position, const CRightHandedSet& orientation) const -- for a mesh main graphic (type 4 or 5) build its render mesh object at the given placement; false for any other graphic
// Leaf: ?GetRenderMeshObject@CTCGraphicAppearance@NGraphicAppearance@@QBE_NAAVC3DMeshObject@@ABVC3DVector@@ABVCRightHandedSet@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004BC750, length 173 bytes (+ int3 padding). __fastcall, `ret 0Ch`.
//         Ego_r.pdb: `?GetRenderMeshObject@CTCGraphicAppearance@NGraphicAppearance@@QBE_NAAVC3DMeshObject@@ABVC3DVector@@AB
//         VCRightHandedSet@@@Z`.
// Callees: CTCBase::PeekWorld() const @ 0x00686A80, the main mesh bank's GetMeshInfo(long) @ 0x00A24270,
//          C3DMeshObject::C3DMeshObject(const C3DMeshInfo*, const C3DVector&, const CRightHandedSet&, float) @ 0x00A36E70,
//          C3DMeshObject::operator= @ 0x004C3380, operator delete @ 0x00BFE9BC, CBaseClass::~CBaseClass @ 0x0099A2E0.
//          Float pool 0x01230A5C = 0.01f.
// Shape: the landed GetMeshObjectAssumingObjectAt (0x004BD160) body on the main graphic: `out = C3DMeshObject(info,
//        position, orientation, RenderSizeX * Scale * 0.01f)`, the temporary built in the 0x78-byte frame, assigned out
//        of line and destroyed inline (vtable store, counted-pointer release re-reading its block, both words zeroed,
//        ~CBaseClass); the bank is a named local read through the world (loaded into eax before the index push).
// Layout: retail CTCGraphicAppearance: Scale +0x34, MainGraphic +0x44 (BankIndex +0x44, RenderSizeX +0x4C, Type +0x51);
//         retail CWorld::PMainMeshBank +0x3C; C3DMeshObject 0x78 bytes (landed model).
void __cdecl operator delete(void* p);                      // 0x00BFE9BC

#include "engine/C3DVector.h"
class CRightHandedSet;
class C3DMeshInfo;

struct SCountBlock {
    long m_references;                                      // +0
    void (__fastcall* m_pfnDestroy)(void*);                 // +4
    void* m_pObject;                                        // +8
};

struct CCountedPointer {
    void* m_pObject;                                        // +0
    SCountBlock* m_pCount;                                  // +4
    ~CCountedPointer()
    {
        if (m_pCount) {
            --m_pCount->m_references;
            if (m_pCount->m_references == 0) {
                m_pCount->m_pfnDestroy(m_pCount->m_pObject);
                delete m_pCount;
            }
        }
        m_pObject = 0;
        m_pCount = 0;
    }
};

#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0

class C3DMeshObject : public CBaseClass { public:                         // vtable 0x01239860, 0x78 bytes
    const C3DMeshInfo* MeshInfo;                            // +0x4
    CCountedPointer    Mesh;                                // +0x8 CCountedPointer<const C3DMeshStats>
    unsigned char      _rest[0x78 - 0x10];                  // +0x10 PositionMatrix .. Scale
    C3DMeshObject(const C3DMeshInfo* info, const C3DVector& position, const CRightHandedSet& orientation, float scale);   // 0x00A36E70
    C3DMeshObject& operator=(const C3DMeshObject& other);   // 0x004C3380
    virtual ~C3DMeshObject();
};

// Defined in the class (FableWin.pdb, lib_3d_mesh_object.hpp line 27): `inline`, a pick-any copy equal to its home 0x004C3200; was a second strong definition.
inline C3DMeshObject::~C3DMeshObject()
{
}

class CMeshDataBank { public:
    const C3DMeshInfo* PeekMesh(unsigned long index) const;             // 0x00A24270 NF35: Ego_r + FableWin ?PeekMesh@CMeshDataBank@@QBEPBVC3DMeshInfo@@K@Z (was GetMeshInfo)
};
class CWorld { public:
    unsigned char _pad00[0x3c];
    CMeshDataBank* PMainMeshBank;                           // +0x3C
};

#pragma pack(push, 2)
class CEngineGraphic { public:                                     // 14 bytes
    unsigned long BankIndex;                                // +0x00
    float AnimStep;                                         // +0x04
    float RenderSizeX;                                      // +0x08
    bool AdditiveAlpha;                                     // +0x0C
    unsigned char Type;                                     // +0x0D
};
#pragma pack(pop)

class CTCBase
{
protected:
    const CWorld& PeekWorld() const;   // 0x00686A80
};

namespace NGraphicAppearance {

class CTCGraphicAppearance : public CTCBase { public:
    unsigned char  _pad00[0x34];
    float          Scale;                                   // +0x34
    unsigned char  _pad38[0x44 - 0x38];
    CEngineGraphic MainGraphic;                             // +0x44
    bool GetRenderMeshObject(C3DMeshObject& out, const C3DVector& position, const CRightHandedSet& orientation) const;
};

bool CTCGraphicAppearance::GetRenderMeshObject(C3DMeshObject& out, const C3DVector& position, const CRightHandedSet& orientation) const
{
    if (MainGraphic.Type != 5 && MainGraphic.Type != 4)
        return false;
    CMeshDataBank* bank = PeekWorld().PMainMeshBank;
    const C3DMeshInfo* meshInfo = bank->PeekMesh(MainGraphic.BankIndex);
    out = C3DMeshObject(meshInfo, position, orientation, MainGraphic.RenderSizeX * Scale * 0.01f);
    return true;
}

}