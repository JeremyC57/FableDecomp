// CAIStateGroup_ServeFood::CAIStateGroup_ServeFood() -- the base class, then the class table; the members stay unset
// Leaf: ??0CAIStateGroup_ServeFood@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008FE616, 18 bytes, thiscall, `ret`.
// Identity: stores the class table 0x0128AA1C (RTTI .?AVCAIStateGroup_ServeFood@@, 17 slots, 14 to 16 pure); Ego_r.pdb and FableWin.pdb.
// Callees: CAIStateGroupBase::CAIStateGroupBase 0x008FD255.
// Class (account C, 2026-12-26): on engine/CAIStateGroup_ServeFood.h; both PDBs mark the constructor compiler-generated, its body stands in the class.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_SERVEFOOD_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_SERVEFOOD_CTOR_INLINE
#pragma optimize("s", on)   // the deleting destructor 0x008FE62D is size-mode code
#include "engine/CAIStateGroup_ServeFood.h"

namespace {
// Fidelity: scaffolding, not retail; unused: a class over the abstract base, so that the compiler writes the constructor of the base out of line
class __declspec(novtable) CAIStateGroup_ServeFoodScaffold : public CAIStateGroup_ServeFood { public: CAIStateGroup_ServeFoodScaffold(); };
#pragma inline_depth(0)
CAIStateGroup_ServeFoodScaffold::CAIStateGroup_ServeFoodScaffold() { }
#pragma inline_depth()
}
