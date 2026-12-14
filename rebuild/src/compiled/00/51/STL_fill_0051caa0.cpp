// std::fill(CNavigationAreaUpdate::CNavigationLayerUpdate* first, CNavigationAreaUpdate::CNavigationLayerUpdate* last, const CNavigationAreaUpdate::CNavigationLayerUpdate& value) -- assign one navigation-layer update (line list and switchable blockages) to every element of a range
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0051CAA0, 50 bytes, `__fastcall` (first ecx, last edx, value pointer
//   on the stack), `ret 4`.
// Identity: 24-byte stride = two 12-byte vectors, each over 16-byte elements (`sar 4` in both callees), assigned
//   through 0x00515320 (+0) and 0x0051BCD0 (+0xc): Ego_r.pdb CNavigationAreaUpdate::CNavigationLayerUpdate
//   {vector<C2DLineF> LineList; vector<CNavigationAreaUpdate::CSwitchableBlockage> SwitchableBlockages} (C2DLineF
//   16 bytes; CSwitchableBlockage = unsigned __int64 + 4-byte STLport list, 16 with alignment). The manifest's
//   "pair<CCharString, CCharString>" is propagated. One caller, 0x0051D732.
// Callees: vector<C2DLineF>::operator= @ 0x00515320, vector<CSwitchableBlockage>::operator= @ 0x0051BCD0.
// Shape: STLport fill with the implicit operator= inline; &val.SwitchableBlockages hoisted.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   STLport 4.6 fill; the algorithm templates are __fastcall here (first/last in ecx/edx, callee pops the value pointer).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0051caa0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$fill@PAVCNavigationLayerUpdate@CNavigationAreaUpdate@@V12@@std@@YIXPAVCNavigationLayerUpdate@CNavigationAreaUpdate@@0ABV12@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_FILL_FASTCALL
#include "engine/CNavigationAreaUpdate.h"
typedef CNavigationAreaUpdate::CNavigationLayerUpdate Layer;

template void __fastcall std::fill(Layer*, Layer*, const Layer&);
