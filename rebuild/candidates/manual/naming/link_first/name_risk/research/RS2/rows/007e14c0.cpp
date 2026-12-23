// NGraphicAppearance::CTCGraphicAppearanceMultipleStaticMeshes::CTCGraphicAppearanceMultipleStaticMeshes(CThing* owner) -- thing-component and appearance-component bases, empty primitive vector and def pointer, then registered with the owner's graphic appearance
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007E14C0, length 80 bytes. Callees: CTCBase::CTCBase(CThing*) @ 0x00686800
// (manifest label "CEngineSubPrimitive2DClockSprite", propagated), CTCGraphicAppearance::RegisterComponent @ 0x004BD390
// (manifest "DoubleLinkedListInsertNode"; it is the Components-list insert of the appearance).
// Vtables: CAGraphicAppearanceComponent 0x0125A170 (the inlined secondary-base constructor's store survives),
// CTCGraphicAppearanceMultipleStaticMeshes 0x0126FFCC (primary) and 0x0126FFB4 (in the component base).
// Only caller: the factory @ 0x004D5E44 (operator new(0x20)).
// Layout from Ego_r.pdb (36 bytes; retail 0x20 with the 12-byte retail vector): CTCBase +0x00..+0x0b,
// CAGraphicAppearanceComponent (vptr only) +0x0c, PrimHandles (vector<CPrimitive*>) +0x10..+0x1b,
// PDef (CDefPointer<CMultiStaticMeshDef const>) +0x1c. Owner side (retail CThing, PDB offsets - 0x10):
// PTCGraphicAppearance +0x64.
// Shape: speed TU (the argument is loaded then pushed); the zero stores sit after both derived vtable stores
// because they belong to member objects with inline constructors (the vector and the def pointer); the
// register call passes the component base pointer kept from the vtable store (`lea eax,[esi+0Ch]`).
// The engine header CTCBase.h is a flattened POD (`void* __vftable`), unusable as a polymorphic base: local model.
// Leaf: ??0CTCGraphicAppearanceMultipleStaticMeshes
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

struct CRetailVector_CPrimitivePtr {                    // retail std::vector: first, last, end (12 bytes)
    NGraphicAppearance::CPrimitive** m_pFirst;
    NGraphicAppearance::CPrimitive** m_pLast;
    NGraphicAppearance::CPrimitive** m_pEnd;
    CRetailVector_CPrimitivePtr() : m_pFirst(0), m_pLast(0), m_pEnd(0) { }
};

class CMultiStaticMeshDef;

struct CDefPointer_CMultiStaticMeshDef {                // one word: the def
    const CMultiStaticMeshDef* m_pDef;
    CDefPointer_CMultiStaticMeshDef() : m_pDef(0) { }
};

namespace NGraphicAppearance {

struct CTCGraphicAppearanceMultipleStaticMeshes : CTCBase, CAGraphicAppearanceComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCGraphicAppearanceMultipleStaticMeshes();
    virtual void OnCreate();
    virtual void OnAppearanceClear();
    virtual bool OnAppearanceDraw(NGraphicAppearance::CTCGraphicAppearance &, const NGraphicAppearance::CGraphicAppearanceDrawInfo &);
    virtual void GetMeshesUsed(std::vector<NGraphicAppearance::CMeshInfo,std::allocator<NGraphicAppearance::CMeshInfo> > &) const;

    CRetailVector_CPrimitivePtr     PrimHandles;        // +0x10
    CDefPointer_CMultiStaticMeshDef PDef;               // +0x1c
    CTCGraphicAppearanceMultipleStaticMeshes(CThing* owner);
};

CTCGraphicAppearanceMultipleStaticMeshes::CTCGraphicAppearanceMultipleStaticMeshes(CThing* owner)
    : CTCBase(*owner), CAGraphicAppearanceComponent(), PrimHandles(), PDef()
{
    ParentThing->PTCGraphicAppearance->RegisterComponent(this);
}

}