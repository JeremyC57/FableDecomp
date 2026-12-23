// CAnimSet::CAnimSet(const CAnimSet&) -- memberwise copy constructor of an animation set: update mode, the two vectors (out-of-line copy ctors), the timing/alpha/priority words, the type byte and the five flag bits
// Leaf: ??0CAnimSet@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00710B80, length 196 bytes (+12 int3), ret 4, returns `this`.
// Callees: vector<short>::vector(const vector&) @ 0x00710700 (catalog "CAnimSet::CopyConstruct_Shorts"),
// vector<CTransitionBlendAlpha>::vector(const vector&) @ 0x007101A0 (catalog "CAnimSet::CopyConstruct_Pairs").
// Layout: Ego_r.pdb CAnimSet (PDB 0x5C with 16-byte vectors; retail 0x54, STLport vectors 12 bytes): UpdateMode +0,
// Anims +4, InternalAlphas +0x10, CurrentPercentageComplete +0x1c .. Priority +0x4c, Type +0x50, bitfield byte +0x51
// (Looping, Finished, Forwards, HadUpdate, OwnedByMainAnim).
// Shape: the compiler-style copy: each one-bit field is merged into the destination byte with `xor ; and mask ; xor`,
// the byte re-read from the source for every bit.
// Names (wfr3 C08): moved off the row-local CAnimSet / CVectorShort / CVectorTransitionBlendAlpha models onto engine/CAnimSet.h (the
//   Ego_r.pdb members at the retail STLport offsets, sizeof 0x54, the copy constructor declared) and the STLport vector copy constructor
//   declared only (FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY: both are out-of-line calls in retail), so the calls bind
//   ??0?$vector@FV?$allocator@F@std@@@std@@QAE@ABV01@@Z (was ??0CVectorShort@@QAE@ABU0@@Z) and
//   ??0?$vector@VCTransitionBlendAlpha@@V?$allocator@VCTransitionBlendAlpha@@@std@@@std@@QAE@ABV01@@Z (was
//   ??0CVectorTransitionBlendAlpha@@QAE@ABU0@@Z).
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#include "engine/CAnimSet.h"

inline CAnimSet::CAnimSet(const CAnimSet& other)
    : UpdateMode(other.UpdateMode), Anims(other.Anims), InternalAlphas(other.InternalAlphas),
      CurrentPercentageComplete(other.CurrentPercentageComplete), LastPercentageComplete(other.LastPercentageComplete),
      Speed(other.Speed), FrameInternalAlphasUpdated(other.FrameInternalAlphasUpdated), CurrentAlpha(other.CurrentAlpha),
      LastAlpha(other.LastAlpha), LastUpdateChange(other.LastUpdateChange), ChangeAlphaBy(other.ChangeAlphaBy),
      PAnimator(other.PAnimator), Flags(other.Flags), TypeFlags(other.TypeFlags), AnimDelay(other.AnimDelay),
      Priority(other.Priority), Type(other.Type)
{
    Looping = other.Looping;
    Finished = other.Finished;
    Forwards = other.Forwards;
    HadUpdate = other.HadUpdate;
    OwnedByMainAnim = other.OwnedByMainAnim;
}

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
#pragma inline_depth(0)
void* ReferenceConstructor(class CAnimSet const & a0) { return new CAnimSet(a0); }
#pragma inline_depth()
}
