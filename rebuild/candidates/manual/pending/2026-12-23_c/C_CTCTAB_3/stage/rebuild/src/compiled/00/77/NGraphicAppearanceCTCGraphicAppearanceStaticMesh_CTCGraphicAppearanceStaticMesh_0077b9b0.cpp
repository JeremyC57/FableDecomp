// NGraphicAppearance::CTCGraphicAppearanceStaticMesh::CTCGraphicAppearanceStaticMesh(CThing& thing) -- initialize and register the appearance component.
// Leaf: ??0CTCGraphicAppearanceStaticMesh@NGraphicAppearance@@QAE@AAVCThing@@@Z
// Identity: proven; RTTI primary vtable0x0126AD6C/secondary0x0126AD50, PDB own CThing& constructor and PrimHandle+16; CAGraphicAppearanceComponent secondary+12/RegisterComponent0x4BD390.
// TU: the destructor 0x0077B9F0 stands behind this constructor in Fable.exe. With both in one file the deleting destructor 0x0077BD20 beside the class
//   table 0x0126AD6C takes the destructor in line (76 bytes), as Fable.exe has it.
#define FABLE_RETAIL_VT_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCESTATICMESH
#define FABLE_RETAIL_CAGRAPHICAPPEARANCECOMPONENT_INLINE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearanceStaticMesh.h"

namespace NGraphicAppearance {

class CTCGraphicAppearance { public:
    void RegisterComponent(CAGraphicAppearanceComponent& component);     // 0x004BD390
    void UnregisterComponent(CAGraphicAppearanceComponent& component);   // 0x004C0000
};

CTCGraphicAppearanceStaticMesh::CTCGraphicAppearanceStaticMesh(CThing& thing)
    : CTCBase(thing), PrimHandle(0)
{
    ParentThing->GetTCGraphicAppearance()->RegisterComponent(*this);
}

CTCGraphicAppearanceStaticMesh::~CTCGraphicAppearanceStaticMesh()
{
    if (!ParentThing->IsDead())
        ParentThing->GetTCGraphicAppearance()->UnregisterComponent(*this);
}

}
