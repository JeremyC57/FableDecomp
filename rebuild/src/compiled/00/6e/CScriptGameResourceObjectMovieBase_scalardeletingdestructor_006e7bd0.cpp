// CScriptGameResourceObjectMovieBase::`scalar deleting destructor'(unsigned int flags) -- the implicit destructor expanded (release PImp, the base vtable, the root destructor), then operator delete when bit 0 is set
// Leaf: ??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E7BD0, length 87 bytes. Slot 0 of vtable 0x01260EF4 (RTTI .?AVCScriptGameResourceObjectMovieBase@@).
// Name (DEF66, 2026-12-09, PRIORITY beh71, F-DEF65-9): the class's own deleting destructor as VC7.1 emits it for the shared header class (virtual, UAEPAXI).
//   Was ??_GCScriptGameResourceObjectMovieBase@@QAEPAXI@Z, the `delete` helper copy of a row-local non-polymorphic model (base as first member, forceinline
//   destructor). The vftable's slot 0 names ??_E, the compiler's weak alias of this ??_G body.
// Layout: the shared retail headers (FABLE_RETAIL_BASE_OBJECT); constructor and destructor are the implicit ones.
#define FABLE_RETAIL_BASE_OBJECT
#include <new>
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"

namespace {
// Fidelity: scaffolding, not retail: a two-element array of the header class makes VC7.1 emit the implicit constructor, and with it the vftable and this
// deleting destructor (the recipe of the landed constructor row 0x007E72A0).
void ReferenceMovieHandleCtor()
{
    CScriptGameResourceObjectMovieBase handles[2];
}
}
