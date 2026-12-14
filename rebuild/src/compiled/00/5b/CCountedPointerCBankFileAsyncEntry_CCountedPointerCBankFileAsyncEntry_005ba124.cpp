// CCountedPointer<CUnprovenPointee_005ba124>::CCountedPointer(const CCountedPointer&) -- copy a counted pointer
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BA124, 25 bytes. Callees: none.
//
// Copies Data and Info from the source and, when there is a count block, takes a reference on it; returns this
// (engine/CCountedPointer.h copy constructor). The catalog's CopyCtor placeholder describes the same body.
// T unresolved: no typed caller names the pointee (the earlier label was propagated), so a stand-in pointee class carries it (CUnproven<Kind>_<addr>, EXTRA_RULES 2026-10-28).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/005b9641/respell/005ba124 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$?0VC3DSkeletalMorph@@@?$CCountedPointer@$$CBVC3DSkeletalMorph@@@@QAE@ABV?$CCountedPointer@VC3DSkeletalMorph@@@@@Z
// Flags: /O2 /Oy /Gr /Os
#include "engine/CCountedPointer.h"
class C3DSkeletalMorph;
template CCountedPointer<const C3DSkeletalMorph>::CCountedPointer(const CCountedPointer<C3DSkeletalMorph>&);
