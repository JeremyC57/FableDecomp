// CAnimFilterOfGroup::~CAnimFilterOfGroup() -- the compiler-generated destructor: destroys Group (+4, ~CCharString 0x0099EAE0), then the inline
//   ~CAnimFilterBase restores its vtable (0x0122FFCC)
// Leaf: ??1CAnimFilterOfGroup@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00739DB0, length 19 bytes, thiscall, `ret`.
// Identity (agent BEH66, run uAF; PRIORITY beh65): FableWin.pdb ??1CAnimFilterOfGroup@@UAE@XZ (0x01DD3590, after ??_E 0x01DD3550; one PDB name set, used as
//   proven, owner 2026-11-30); bound here at HEAD by 0x008C37C0 and 0x0073FD80 (reloc_bindings). The body is CAnimFilterOfGroup's (Ego_r: CCharString Group +4,
//   GroupCRC +8, : CAnimFilterBase): the member destructor, then the base's inline destructor's vtable store, no own vtable store (implicit; virtual through
//   CAnimFilterBase's virtual destructor, hence UAE). Was the made-up ??1CAnimFilterNamed_00739db0@@QAE@XZ on a row-local novtable model.
// Model: engine/CAnimFilterOfGroup.h with FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR (the branch with the implicit destructor, as the landed users 0x0073FC10 /
//   0x0073FCE0 compile it), so this row's copy is the same pick-any COMDAT those objects emit.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27   // 0x0041CCE4 as in Fable.exe
#include "fable_string.h"
#include "engine/CAnimFilterOfGroup.h"

namespace {
// Fidelity: scaffolding, not retail (the NF535-1 / NF542 form, as 0x00873A10): this internal, never-called use makes VC7.1 emit the implicit
//   destructor as a pick-any COMDAT, the copy retail kept at 0x00739DB0 (the qualified call names ??1, not ??_G: GOTCHAS NF423).
#pragma inline_depth(0)
void EmitAnimFilterOfGroupDestructor(CAnimFilterOfGroup* filter)
{
    filter->CAnimFilterOfGroup::~CAnimFilterOfGroup();
}
#pragma inline_depth()
}
