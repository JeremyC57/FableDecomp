// NUISystem::CDraggableInto::~CDraggableInto() -- destroy a drop-target control: delete its owned action list (PActions), then the CHoverable base
// Leaf: ??1CDraggableInto@NUISystem@@UAE@XZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00558FD0, 74 bytes, tail-jumps to NUISystem::CHoverable::~CHoverable 0x0055BC30.
// Identity: stores the three NUISystem::CDraggableInto vtables 0x0124B2D4 / 0x0124B2B0 (+4) / 0x0124B2A8 (+0x18)
//   (rtti-vtables.tsv; slot 0 of the primary vtable is the landed `scalar deleting destructor' 0x00559040, which inlines
//   this same body); Ego_r.pdb / FableWin.pdb ??1CDraggableInto@NUISystem@@UAE@XZ. Catalog label "~CDraggableInto" right,
//   module "CDraggableInto" missing its namespace.
// Callees: _List_base<CCountedPointer<NUISystem::CAction> >::clear() 0x005356A0, free 0x00BFEA14 (the list's sentinel),
//   operator delete 0x00BFE9BC (the list object), NUISystem::CHoverable::~CHoverable 0x0055BC30 (landed).
// Layout / shape: the landed 0x00559040 model (three-vptr CHoverable base, PActions +0x16c retail = PDB +0x19c minus the
//   0x30 bytes the retail CHoverable base is smaller); the user destructor is `delete PActions;`, the STLport list
//   destructor inline (out-of-line clear, then `if (_M_node) free`).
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
CDraggableInto::~CDraggableInto()
{
    delete PActions;
}
}
