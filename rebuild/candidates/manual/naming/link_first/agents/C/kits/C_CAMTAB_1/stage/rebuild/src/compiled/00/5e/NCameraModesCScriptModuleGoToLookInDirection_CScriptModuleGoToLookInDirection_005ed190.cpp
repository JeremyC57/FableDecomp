// NCameraModes::CScriptModuleGoToLookInDirection::CScriptModuleGoToLookInDirection(const C3DVector& goTo, const C3DVector& lookDirection) -- CScriptModuleBase(), vtable, copy both vectors, then normalise the look direction
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005ED190, length 123 bytes.
// Leaf: ??0CScriptModuleGoToLookInDirection@NCameraModes@@QAE@ABVC3DVector@@0@Z
// Callees: CScriptModuleBase::CScriptModuleBase @ 0x005ED070. Vtable 0x01255F9C =
// NCameraModes::CScriptModuleGoToLookInDirection (rtti-vtables.tsv); the manifest label
// "C3DPositionInterpolator::C3DPositionInterpolator" is propagated (its only caller is the module factory at 0x005ED24F).
// Layout: PDB CScriptModuleGoToLookInDirection (0x64 bytes): GoTo +0x4c, LookDirection +0x58 over the 0x4c-byte
// CScriptModuleBase (as the landed Update 0x00851E70 and the sibling Dolly constructor 0x008AAE80).
// Shape: the vectors copy as three dword moves each (the engine's memberwise C3DVector copy constructor); the
// inline Normalise() multiplies each component by `1.0f / Magnitude()` (`fdivr [1.0f]`), Magnitude being the
// intrinsic sqrt of x*x + y*y + z*z (VC keeps the three components on the x87 stack and squares the copies).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NCAMERAMODES_CSCRIPTMODULE_CONSTRUCTORS
#define FABLE_RETAIL_C3DVECTOR
#include "engine/NCameraModes_CScriptModuleGoToLookInDirection.h"

NCameraModes::CScriptModuleGoToLookInDirection::CScriptModuleGoToLookInDirection(const C3DVector& go_to, const C3DVector& look_direction)
    : GoTo(go_to), LookDirection(look_direction)
{
    LookDirection /= LookDirection.GetMagnitude();
}

namespace {
// Scaffolding, not retail: with this explicit call the compiler emits ~CScriptModuleGoToLookInDirection and expands it in the deleting destructor, as Fable.exe has both.
// Internal to this file; never called.
void ReferenceDestructor(NCameraModes::CScriptModuleGoToLookInDirection& a) { a.NCameraModes::CScriptModuleGoToLookInDirection::~CScriptModuleGoToLookInDirection(); }   // Fidelity: scaffolding, not retail; unused: with it the compiler expands the implicit destructor in the deleting destructor, as Fable.exe has it
}
