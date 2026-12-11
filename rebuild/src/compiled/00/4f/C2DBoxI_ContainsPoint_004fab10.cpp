// Port (NF534 P6, 2026-11-30): the row-local C2DBoxI / C2DPointI views move onto engine/C2DBoxI.h (FABLE_RETAIL_UPDATE_NEAREST_INTERESTING declares
// Leaf: ?ContainsPoint@C2DBoxI@@QBE_NABVC2DCoordI@@@Z
//   the out-of-line member; landed siblings 0x00434740 / 0x0049C810 include the header); self ?ContainsPoint@C2DBoxI@@QBEHPBUC2DPointI@@@Z ->
//   Ego_r / FableWin ?ContainsPoint@C2DBoxI@@QBE_NABVC2DCoordI@@@Z (reference, bool). Upper bounds excluded on both axes.
// Coordinator fix (C32X, ruling R-LNK2005-HEADER, 2026-12-11): the row defined C2DBoxI::ContainsPoint strongly out of line (declared by
//   FABLE_RETAIL_UPDATE_NEAREST_INTERESTING), so the includers of the in-class body under FABLE_RETAIL_CWORLDMAP_NAVIGATION_AREA_UPDATE_PASS31
//   (FableWin 0x01C82100), whose objects emit it as a pick-any COMDAT (Codex pass 32 row 0x0053E9A0 CScrollingViewport::ProcessEvent, its
//   PICKANY list), gave LNK2005 in the /FORCE link. The row now takes that in-class body and makes this object emit it out of line through an
//   anonymous-namespace helper, so it emits the one pick-any COMDAT like every includer (GOTCHAS nf86 / nf88). Same body text as before.
#define FABLE_RETAIL_CWORLDMAP_NAVIGATION_AREA_UPDATE_PASS31
#include "engine/C2DBoxI.h"

namespace {
// Fidelity: scaffolding, not retail: takes the address of the shared in-class C2DBoxI::ContainsPoint so this object emits it out of line as
// a pick-any COMDAT (retail 0x004FAB10 is that out-of-line copy). Internal to this TU; never called.
bool (C2DBoxI::* ReferenceContainsPoint())(const C2DCoordI&) const
{
    return &C2DBoxI::ContainsPoint;
}
}
