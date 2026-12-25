// NGraphicAppearance::CTCGraphicAppearanceAnimatedMesh::CTCGraphicAppearanceAnimatedMesh(CThing& thing) -- initialize and register the appearance component.
// Leaf: ??0CTCGraphicAppearanceAnimatedMesh@NGraphicAppearance@@QAE@AAVCThing@@@Z
// Identity: proven; RTTI primary vtable0x0126ACDC/secondary0x0126ACC0, PDB own CThing& constructor and PrimHandle+16; CAGraphicAppearanceComponent secondary+12/RegisterComponent0x4BD390.
// TU: the destructor 0x0077B290 stands behind this constructor in Fable.exe. With both in one file the deleting destructor 0x0077B6B0 beside the class
//   table 0x0126ACDC takes the destructor in line (80 bytes), as Fable.exe has it.
#define FABLE_RETAIL_VT_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCEANIMATEDMESH
#define FABLE_RETAIL_CAGRAPHICAPPEARANCECOMPONENT_INLINE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearanceAnimatedMesh.h"

namespace NGraphicAppearance {

class CTCGraphicAppearance { public:
    void RegisterComponent(CAGraphicAppearanceComponent& component);     // 0x004BD390
    void UnregisterComponent(CAGraphicAppearanceComponent& component);   // 0x004C0000
};

CTCGraphicAppearanceAnimatedMesh::CTCGraphicAppearanceAnimatedMesh(CThing& thing)
    : CTCBase(thing), PrimHandle(0)
{
    ParentThing->GetTCGraphicAppearance()->RegisterComponent(*this);
}

CTCGraphicAppearanceAnimatedMesh::~CTCGraphicAppearanceAnimatedMesh()
{
    if (!ParentThing->IsDead())
        ParentThing->GetTCGraphicAppearance()->UnregisterComponent(*this);
}

}
