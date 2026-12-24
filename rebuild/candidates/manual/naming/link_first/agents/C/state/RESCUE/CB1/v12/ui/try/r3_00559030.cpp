// [thunk] NUISystem::CDraggableInto::`vector deleting destructor' `adjustor{24}'(unsigned int) -- secondary-vtable (+0x18) entry: this -= 0x18, jump to the deleting destructor 0x00559040
// Leaf: ??_ECDraggableInto@NUISystem@@WBI@AEPAXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00559030, 8 bytes: `sub ecx,0x18 ; jmp 0x00559040'. Slot 0 of NUISystem::CDraggableInto's vtable 0x0124B2A8
//   (rtti-vtables.tsv; the catalog's "vfunc_0"). Compiler-generated adjustor thunk: the class's virtual destructor overrides the
//   destructor of the base whose vptr sits at +0x18, so that base's vtable gets a thunk that rebases `this' to the full object and
//   tail-jumps to NUISystem::CDraggableInto::`scalar deleting destructor' 0x00559040 (landed, slot 0 of the primary vtable 0x0124B2D4).
//   Thunks are not in the PDB name sets (no symbol records); the spelling is VC7.1's own: the vtable entry is the weak ??_E alias of the ??_G, so the thunk is ??_E...W<adj>AE and jumps to ??_E (resolved to ??_G 0x00559040; no delete[] of the class exists, so no vector form).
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
