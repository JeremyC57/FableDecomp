// CParentDefClassBase::CParentDefClassBase() -- inlined CDefClassBase part (no manager, status bits clear), own vtable, an unset instantiation name (-1) and an empty, clean sub-def map
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00430370, length 51 bytes.
// Leaf: ??0CParentDefClassBase@@QAE@XZ
// Callees: CResource::CResource @ 0x009FBEC0. Vtable 0x01230CBC = CParentDefClassBase (rtti-vtables.tsv).
// Shape: the whole CDefClassBase constructor (0x0042D9E0) is inline here, so its vtable store is dead
// and only CResource's out-of-line constructor is called; the CDefString and CVectorMap member
// constructors are inline (-1 and three null pointers + the Dirty byte, sharing the eax zero).
// Layout: engine/CParentDefClassBase.h (retail 0x39 bytes: InstantiationName +0x25, the 16-byte CVectorMap SubDefInfoMap +0x29).
// Header port (HP1, 2026-11-29; R3 debt, T3 c31 0x00430370): the body is the shared inline CParentDefClassBase() of
//   engine/CParentDefClassBase.h (opt-in FABLE_RETAIL_DEF_CLASS_BASE_CTORS, with the inline CDefClassBase defaults; the Codex pass 31 row
//   0x00625160 emits it pick-any from there, EQ to this address), so this object emits it as a pick-any COMDAT, not a strong copy (the
//   local models are gone).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_PDCB_TYPED_MEMBERS
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#include <new>
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/CParentDefClassBase.h"

namespace {
// Fidelity: scaffolding, not retail: CParentDefClassBase is abstract (Transfer / Copy / GetSizeofClass are pure), so the smallest out-of-line
//   use of the header's inline constructor is a never-instantiated derived class whose own constructor is compiled with inline expansion
//   off (novtable: no vtable of its own); this object then emits ??0CParentDefClassBase@@QAE@XZ as a pick-any COMDAT. Internal to this TU.
class __declspec(novtable) TParentDefUse : public CParentDefClassBase {
public:
    TParentDefUse();
};
#pragma inline_depth(0)
TParentDefUse::TParentDefUse()
{
}
#pragma inline_depth()
}
