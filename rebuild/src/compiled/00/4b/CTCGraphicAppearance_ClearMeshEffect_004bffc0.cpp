// NGraphicAppearance::CTCGraphicAppearance::ClearHighlighted(void* owner) -- clears the owner's highlight: a tail call of ClearMeshEffect(owner)
// Leaf: ?ClearHighlighted@CTCGraphicAppearance@NGraphicAppearance@@QAEXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004BFFC0, 5 bytes: `jmp 0x004BFE20` (ClearMeshEffect, same arguments, thiscall `ret 4` there).
// Name: Ego_r.pdb + FableWin.pdb ?ClearHighlighted@CTCGraphicAppearance@NGraphicAppearance@@QAEXPAX@Z; callers 0x00646738, 0x0064C05D,
//   0x0079EADD, 0x007CC170, 0x007CE3A9 / 0x007CE3D9 / 0x007CE409, 0x007D8EE2, 0x008F182A, 0x008F19E8 (the table already binds this name here,
//   witness 0x007CE390). Callee: ?ClearMeshEffect@CTCGraphicAppearance@NGraphicAppearance@@QAEXPAX@Z 0x004BFE20 (bound, witness 0x004BFF60).
// Respell (C32X, 2026-12-11): was the free stand-in `extern "C" void Forward()` (leaf _Forward) over `ForwardTarget_004bfe20`; now the member
//   defined inline in the shared engine/NGraphicAppearance_CTCGraphicAppearance.h (FABLE_RETAIL_CTCGRAPHICAPPEARANCE_ORIGINAL_CURSOR_HELPERS,
//   the variant the landed caller 0x0064BFBA compiles), emitted here as the same pick-any COMDAT that caller emits (identical bytes), so the
//   two objects link beside each other (an out-of-line definition here was a strict COMDAT and a duplicate of that copy).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_HIGHLIGHT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_ORIGINAL_CURSOR_HELPERS
#include "engine/ETCInterfaceType.h"
#include "engine/CRGBColour.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the shared inline NGraphicAppearance::CTCGraphicAppearance::ClearHighlighted out of
// line as a pick-any COMDAT (retail 0x004BFFC0 is that out-of-line copy). Internal to this TU; never called.
void (NGraphicAppearance::CTCGraphicAppearance::* ReferenceClearHighlighted())(void*)
{
    return &NGraphicAppearance::CTCGraphicAppearance::ClearHighlighted;
}
}
