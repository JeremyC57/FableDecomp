// CTBaseSingleton<CEngineManager>::`scalar deleting destructor'(unsigned int flags) -- the inline empty destructor (restores the class's
//   vtable), then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_G?$CTBaseSingleton@VCEngineManager@@@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004360F0, 31 bytes, thiscall `ret 4`; slot 0 of ??_7?$CTBaseSingleton@VCEngineManager@@@@6B@ 0x0123156C
//   (its RTTI type name is .?AV?$CTBaseSingleton@VCEngineManager@@@@).
// Name: Ego_r.pdb ??_G?$CTBaseSingleton@VCEngineManager@@@@UAEPAXI@Z (0x00428F40); FableWin.pdb lists the ??_E alias (0x018F2250).
//   Callee: operator delete 0x00BFE9BC.
// Respell (link-first, LINK_OWN_NAMES): was ??_GCTBaseSingleton@@UAEPAXI@Z, a deleting destructor of a row-local non-template
//   `struct CTBaseSingleton` that four rows shared. Same form as the landed row 0x009C5B60 (CTBaseSingleton<CFileInstaller>).
#define FABLE_RETAIL_CTBASESINGLETON_INLINE_DTOR_PASS32
#include <new>
#include "engine/CTBaseSingleton.h"
class CEngineManager;

namespace {
// Fidelity: scaffolding, not retail: a TU-internal class whose implicit constructor runs the singleton base's inline protected constructor
// (its vtable store), so this object emits ??_7?$CTBaseSingleton@VCEngineManager@@@@6B@ and with it this deleting destructor as pick-any
// COMDATs (GOTCHAS nf86 / nf88; retail's 0x004360F0 is that copy). Internal to this TU; never called.
struct __declspec(novtable) ProbeCEngineManagerSingleton : CTBaseSingleton<CEngineManager> {
};
void ReferenceCEngineManagerSingletonVtable(void* where)
{
    new (where) ProbeCEngineManagerSingleton;
}
}
