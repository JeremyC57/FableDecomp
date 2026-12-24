// NUISystem::CDraggableInto::`scalar deleting destructor'(unsigned int flags) -- destroy a drop-target control (delete its owned action list, then the CHoverable base) and free it when flags bit 0 is set
// Leaf: ??_GCDraggableInto@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00559040, 95 bytes, `ret 4`. Vtable slot 0 of NUISystem::CDraggableInto 0x0124B2D4
//   (rtti-vtables.tsv); the adjustor thunks 0x00559020 (vtable 0x0124B2B0) and 0x00559030 (0x0124B2A8) jump here.
// Callees: _List_base<CCountedPointer<NUISystem::CAction> >::clear() 0x005356A0, free 0x00BFEA14 (the list's sentinel),
//   operator delete 0x00BFE9BC (the list object, then `this`), NUISystem::CHoverable::~CHoverable 0x0055BC30 (landed).
// Label correction: catalogued as "CHoverable_Destructor"; the vtables are NUISystem::CDraggableInto's.
// Layout: the three-vptr component bases of the landed CHoverable / CKeyRedefiner models (+0x00, +0x04, +0x18);
//   Ego_r.pdb CDraggableInto (0x1a0) puts PActions at +0x19c, retail +0x16c (the CHoverable base is 0x30 bytes smaller).
// Shape: the user destructor `delete PActions;` -- the member is loaded and null-tested around the three derived vtable
//   stores, the list's inline destructor (STLport `~_List_base`: out-of-line clear, then `if (_M_node) free`) and the
//   operator delete are inlined; then the CHoverable base destructor and the flag-tested delete of the `??_G`.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDRAGGABLEINTO_OVERRIDES
#include "engine/NUISystem_CDraggableInto.h"
// Scaffolding: the shared texts of ~CCountedPointer and ReleaseData, specialized only to give their copies in this object the size shape they have in Fable.exe
// (0x00429B72, 0x00429160). The state at the end of a file holds for all template members alike, and the others here are in the speed state.
#pragma optimize("s", on)
template <> inline void CCountedPointer<NUISystem::CAction>::ReleaseData()
{
    if (Info) {
        --Info->RefCount;
        if (Info->RefCount == 0) {
            Info->DeleteFunc(Info->Data);
            delete Info;
        }
    }
    Data = 0;
    Info = 0;
}
template <> inline CCountedPointer<NUISystem::CAction>::~CCountedPointer()
{
    ReleaseData();
}
#pragma optimize("", on)
namespace NUISystem {
inline CDraggableInto::~CDraggableInto()
{
    delete PActions;
}

// not part of the retail body: the expanded destructor stores the class tables, and with them VC7.1 writes the deleting destructor and its thunks
void DestroyOne(CDraggableInto* component)
{
    component->CDraggableInto::~CDraggableInto();
}
}
