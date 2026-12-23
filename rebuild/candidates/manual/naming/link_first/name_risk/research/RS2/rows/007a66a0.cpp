// NGraphicAppearance::CTCGraphicAppearanceReplaceableMesh::CTCGraphicAppearanceReplaceableMesh(CThing* owner) -- thing-component and appearance-component bases, not replaced, mesh index/primitive/def cleared, then registered with the owner's graphic appearance
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007A66A0, length 80 bytes. Callees: CTCBase::CTCBase(CThing*) @ 0x00686800
// (manifest label "CEngineSubPrimitive2DClockSprite", propagated), CTCGraphicAppearance::RegisterComponent @ 0x004BD390
// (manifest "DoubleLinkedListInsertNode").
// Vtables: CAGraphicAppearanceComponent 0x0125A170, CTCGraphicAppearanceReplaceableMesh 0x0126CB7C (primary) and
// 0x0126CB60 (in the component base). Only caller: the factory @ 0x004D4D71 (operator new(0x20)).
// Layout from Ego_r.pdb (32 bytes): CTCBase +0x00..+0x0b, CAGraphicAppearanceComponent (vptr only) +0x0c,
// Replaced (bool) +0x10, MeshIndex (ulong) +0x14, PrimHandle (CPrimitive*) +0x18,
// PDef (CDefPointer<CReplaceableMeshDef const>) +0x1c. Owner side (retail CThing): PTCGraphicAppearance +0x64.
// Shape: the three plain initialisers are scheduled BEFORE the derived vtable stores, the def pointer (a member
// object with an inline constructor) after them; the zeroes share one register (`xor ecx,ecx`).
// The engine header CTCBase.h is a flattened POD (`void* __vftable`), unusable as a polymorphic base: local model.
// Leaf: ??0CTCGraphicAppearanceReplaceableMesh
// Naming (NF449 gen, 2026-11-25): callee-only respell of this row's base / member construct calls to the PDB constructor spelling
//   (T1 tracker; target self rows' Leaf): the row's own bodiless model ctor takes the PDB parameter types, call sites pass *x:
//   0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z (was ??0CTCBase@@QAE@PAVCThing@@@Z)
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
#include "stlport/fable_containers.h"
class CCharString; enum ETCInterfaceType;
namespace NGraphicAppearance { class CGraphicAppearanceDrawInfo; class CMeshInfo; class CTCGraphicAppearance; }
class CThing;

namespace NGraphicAppearance {

class CAGraphicAppearanceComponent;
class CPrimitive;

}

struct CTCGraphicAppearance {
    void RegisterComponent(NGraphicAppearance::CAGraphicAppearanceComponent* component);   // 0x004BD390
};

class CThing { public:
    unsigned char         _pad_0x00[0x64];
    CTCGraphicAppearance* PTCGraphicAppearance;         // +0x64 (retail)
};


namespace NGraphicAppearance {

class CAGraphicAppearanceComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool OnAppearanceDraw(NGraphicAppearance::CTCGraphicAppearance &, const NGraphicAppearance::CGraphicAppearanceDrawInfo &) = 0;
    virtual void OnAppearanceClear() = 0;
    virtual void GetMeshesUsed(std::vector<NGraphicAppearance::CMeshInfo,std::allocator<NGraphicAppearance::CMeshInfo> > &) const;
    virtual void GetTexturesUsed(std::vector<long,std::allocator<long> > &) const;
    virtual bool IsAppearanceSentEveryRenderFrame();
 public:                   // vtable 0x0125A170
    CAGraphicAppearanceComponent() { }
};

}

class CReplaceableMeshDef;

struct CDefPointer_CReplaceableMeshDef {                // one word: the def
    const CReplaceableMeshDef* m_pDef;
    CDefPointer_CReplaceableMeshDef() : m_pDef(0) { }
};

namespace NGraphicAppearance {

class CTCGraphicAppearanceReplaceableMesh : public CTCBase, public CAGraphicAppearanceComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCGraphicAppearanceReplaceableMesh();
    virtual void OnCreate();
    virtual void OnAppearanceClear();
    virtual bool OnAppearanceDraw(NGraphicAppearance::CTCGraphicAppearance &, const NGraphicAppearance::CGraphicAppearanceDrawInfo &);
    virtual void GetMeshesUsed(std::vector<NGraphicAppearance::CMeshInfo,std::allocator<NGraphicAppearance::CMeshInfo> > &) const;
 public:
    bool                            Replaced;           // +0x10
    unsigned long                   MeshIndex;          // +0x14
    CPrimitive*                     PrimHandle;         // +0x18
    CDefPointer_CReplaceableMeshDef PDef;               // +0x1c
    CTCGraphicAppearanceReplaceableMesh(CThing* owner);
};

CTCGraphicAppearanceReplaceableMesh::CTCGraphicAppearanceReplaceableMesh(CThing* owner)
    : CTCBase(*owner), CAGraphicAppearanceComponent(), Replaced(false), MeshIndex(0), PrimHandle(0), PDef()
{
    ParentThing->PTCGraphicAppearance->RegisterComponent(this);
}

}