// CBaseClassNonCopyable::CBaseClassNonCopyable() -- protected default constructor: install the CBaseClassNonCopyable vtable and return this
// Leaf: ??0CBaseClassNonCopyable@@IAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0099A2F0, 9 bytes, thiscall: `mov eax,ecx ; mov [eax],0129A7C4h ; ret`.
// Identity: the stored vtable 0x0129A7C4 is CBaseClassNonCopyable's (rebuild/manifest/rtti-vtables.tsv; slot 0 =
//   0x0099A470); Ego_r.pdb's name set has `??0CBaseClassNonCopyable@@IAE@XZ` (protected) and the protected virtual
//   destructor `??1CBaseClassNonCopyable@@MAE@XZ`. 364 call sites: every non-copyable engine object's constructor
//   runs it first.
// Fix (sweep2 1g): the landed text modelled a `class CBase` with no `// Leaf:` line, so grading fell back to the only
//   function in the object; the model now names the real class, access and leaf.
// Copies (GEN5, 2026-12-22): on the shared header classes. This unit emits the vftable 0x0129A7C4 and with it the deleting destructor; retail's (0x0099A470) expands both
//   destructors, so they are inline here. The base constructor is expanded in place (one vftable store is left).
#define FABLE_RETAIL_CBASECLASS_INLINE_DESTRUCTOR_PASS32
#include "engine/CBaseClassNonCopyable.h"

CBaseClass::CBaseClass()                                 // 0x0099A2D0, an include-only row of this unit
{
}

inline CBaseClassNonCopyable::~CBaseClassNonCopyable() { }

CBaseClassNonCopyable::CBaseClassNonCopyable()
{
}
