// CTBaseSingleton<CCodeSectionManager>::`scalar deleting destructor'(unsigned int flags) -- the inline empty destructor (restores the class's
//   vtable), then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_G?$CTBaseSingleton@VCCodeSectionManager@@@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009F0710, 31 bytes, thiscall `ret 4`; slot 0 of ??_7?$CTBaseSingleton@VCCodeSectionManager@@@@6B@ 0x0129C75C
//   (its RTTI type name is .?AV?$CTBaseSingleton@VCCodeSectionManager@@@@).
// Name: Ego_r.pdb ??_G?$CTBaseSingleton@VCCodeSectionManager@@@@UAEPAXI@Z (0x00B42AA0); FableWin.pdb lists the ??_E alias (0x03168BD0).
//   Callee: operator delete 0x00BFE9BC.
// Respell (link-first, LINK_OWN_NAMES): was ??_GCTBaseSingleton@@UAEPAXI@Z, a deleting destructor of a row-local non-template
//   `struct CTBaseSingleton` that four rows shared. Same form as the landed row 0x009C5B60 (CTBaseSingleton<CFileInstaller>).
#define FABLE_RETAIL_CTBASESINGLETON_INLINE_DTOR_PASS32
#include <new>
#include "engine/CTBaseSingleton.h"
class CCodeSectionManager;

namespace {
// Fidelity: scaffolding, not retail: a TU-internal class whose implicit constructor runs the singleton base's inline protected constructor
// (its vtable store), so this object emits ??_7?$CTBaseSingleton@VCCodeSectionManager@@@@6B@ and with it this deleting destructor as pick-any
// COMDATs (GOTCHAS nf86 / nf88; retail's 0x009F0710 is that copy). Internal to this TU; never called.
struct __declspec(novtable) ProbeCCodeSectionManagerSingleton : CTBaseSingleton<CCodeSectionManager> {
};
void ReferenceCCodeSectionManagerSingletonVtable(void* where)
{
    new (where) ProbeCCodeSectionManagerSingleton;
}
}
