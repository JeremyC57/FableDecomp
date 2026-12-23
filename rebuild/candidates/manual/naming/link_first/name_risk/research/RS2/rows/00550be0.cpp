// NUISystem::CMesh::SetOrientation(CRightHandedSet& orientation) -- store the mesh's orientation frame
// Leaf: ?SetOrientation@CMesh@NUISystem@@UAEXAAVCRightHandedSet@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00550BE0, 47 bytes (`ret 4`), no callees.
// Label: CMesh vtable 0x01249F9C slot 148 (rtti-vtables.tsv); Ego_r.pdb names
// ?SetOrientation@CMesh@NUISystem@@UAEXAAVCRightHandedSet@@@Z (a non-const reference).
// Layout: Ego_r.pdb CMesh Orientation (CRightHandedSet, 24 bytes) at PDB +0x1a4; NUISystem::CSprite-family own
// members sit 0x30 below their PDB offsets in retail, so Orientation +0x174, RotationAxis +0x18c,
// RotationSpeed +0x198 (the same offsets slot 1, 0x00550070, reads).
// Shape: `add ecx,174h` then a six-dword memberwise copy through edx (the address of the member formed once).
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT
#include "engine/C3DVector.h"
#include "engine/NUISystem_CChangingStateComponent.h"
class CEnginePrimitiveHandle; class CIEngine; class CRightHandedSet; enum EEngineGraphicType;
namespace NUISystem { class CComponent; }

class CRightHandedSet { public:
    C3DVector Up;
    C3DVector Forward;
};

namespace NUISystem {
class CMesh : public NUISystem::CChangingStateComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CMesh();
    virtual void Draw(CIEngine &, CEnginePrimitiveHandle *, long, long*, NUISystem::CComponent *);
    virtual unsigned long GetMeshIndex();
    virtual void SetMeshIndex(unsigned long);
    virtual void SetHeight(unsigned long);
    virtual void SetWidth(unsigned long);
    virtual void SetAnimationIndex(unsigned long);
    virtual void SetMeshType(EEngineGraphicType);
    virtual void Initialise();
    virtual void Update(float);
    virtual void SetOrientation(CRightHandedSet &);
 public:
    unsigned char _pad00[0x18];
    CRightHandedSet Orientation;            // +0x174
    C3DVector RotationAxis;                 // +0x18c
    float RotationSpeed;                    // +0x198
    
};
void CMesh::SetOrientation(CRightHandedSet & orientation)
{
    Orientation = orientation;
}
}