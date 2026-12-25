// NUISystem::CFrontEndButton::CFrontEndButton(long owner) -- CClickable(owner), the three vtables of the button, empty Actions / ActionsOnDelete vectors and UIActionParams list, then GetDataFromDef()
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0054E0B0, length 111 bytes.
// Callees: NUISystem::CClickable::CClickable(long) @ 0x0055B460, malloc @ 0x00BFEA0E (the list's 12-byte sentinel node),
// CFrontEndButton::GetDataFromDef() @ 0x0054DF50.
// Label correction: the manifest's "CDynamicList::CDynamicList" is a propagated name; the three vtables stored (0x01249554 / 0x01249530 /
// 0x01249528) are NUISystem::CFrontEndButton's in rtti-vtables.tsv. Layout: the retail NUISystem chain is 0x30 smaller than the PDB
// (CClickable 0x194, as in the landed CNavButton constructor 0x00558B90), so m_fLastInputTime +0x194 (not initialised here), Actions
// (STLport vector<CCountedPointer<CAction>>, 12 bytes) +0x198, ActionsOnDelete +0x1a4, UIActionParams (STLport list) +0x1b0.
// Shape: base call, the three vtable stores, then the vectors' six zero words from eax (member objects with inline constructors after the
// vtables; the end-of-storage word is STLport's _STLP_alloc_proxy), the list's node word zeroed, the sentinel allocated and linked to
// itself through a local before it is stored, then the GetDataFromDef call; returns `this`.
// Leaf: ??0CFrontEndButton@NUISystem@@QAE@J@Z
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CFRONTENDBUTTON_MEMBERS
#define FABLE_RETAIL_CFRONTENDBUTTON_OVERRIDES
#include "engine/NUISystem_CFrontEndButton.h"
namespace NUISystem {
CFrontEndButton::CFrontEndButton(long owner)
    : CClickable(owner)
{
    GetDataFromDef();
}
}
// The template members of this object that Fable.exe keeps out of line are size-shaped there (~CCountedPointer<CAction> 0x00429B72, list<CActionParam*> 0x0042A141 and 0x0042AB1C, 0x0042AB01); VC7.1 gives a template member the state at the end of the file.
#pragma optimize("s", on)
