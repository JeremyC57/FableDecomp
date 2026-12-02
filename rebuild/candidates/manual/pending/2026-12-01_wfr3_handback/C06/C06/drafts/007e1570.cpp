// NGraphicAppearance::CTCGraphicAppearanceMultipleStaticMeshes::OnCreate() -- vtable slot 4: once the owner exists, fetch the component's CMultiStaticMeshDef sub-def from the owner's def
// Leaf: ?OnCreate@CTCGraphicAppearanceMultipleStaticMeshes@NGraphicAppearance@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007E1570, 22 bytes (+10 int3 padding).
// Name: slot 4 of the vtable 0x0126FFCC (rtti-vtables.tsv); slot 4 of the sibling CTCGraphicAppearanceSprite
// vtable is the landed OnCreate 0x0077C480 (empty), so this slot is the component's OnCreate.
// Callees: CDefClassBase::GetSubDef<CMultiStaticMeshDef>(CDefPointer<T>&) @ 0x007E1400 (landed as
// GetSubDef_007e1400; its bool result is dropped).
// Layout: as the landed constructor 0x007E14C0: CTCBase (vptr, ParentThing +4), the appearance-component
// base vptr +0x0C, PrimHandles +0x10, PDef (CDefPointer<CMultiStaticMeshDef const>) +0x1C. Retail CThing holds its
// def pointer (a CDefClassBase*) at +0x70.
// Shape: `this` is copied to eax first (kept for the `add eax,1Ch` argument), the owner's def is loaded
// into ecx and null-tested, the call is the `if` body; plain `ret`.
// Naming (wfr3 C06): the sub-def call is the member template declared in engine/CDefClassBase.h (declaration only;
//   CDefClassBase_GetSubDef.h is not included, so the call stays out of line) on the shared engine/CDefPointer.h handle:
//   ??$GetSubDef@VCMultiStaticMeshDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCMultiStaticMeshDef@@@@@Z, the target's own self (was the stand-in ?GetSubDef_007e1400@CDefClassBase@@QAE_NAAUCDefPointer@@@Z
//   over row-local CDefClassBase / CDefPointer models). CMultiStaticMeshDef is only named here (forward declaration).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
class CMultiStaticMeshDef;

class CThing { public:
    unsigned char  _pad_0x00[0x70];
    CDefClassBase* PDef;                                // +0x70 (retail)
};


class CTCBase { public:
    virtual void v00();
    CThing* ParentThing;                                // +0x04
    bool    ToBeRemoved;                                // +0x08
    bool    IsInGlobalUpdateTCs;                        // +0x09
};

namespace NGraphicAppearance {

class CPrimitive;

class CAGraphicAppearanceComponent { public:
    virtual void v00();
};

struct CTCGraphicAppearanceMultipleStaticMeshes : CTCBase, CAGraphicAppearanceComponent {
    CPrimitive** PrimHandles[3];                        // +0x10 retail vector<CPrimitive*>
    CDefPointer<const CMultiStaticMeshDef> PDef;            // +0x1C
    virtual void OnCreate();
};

void CTCGraphicAppearanceMultipleStaticMeshes::OnCreate()
{
    if (ParentThing->PDef)
        ParentThing->PDef->GetSubDef(&PDef);
}

} // namespace NGraphicAppearance