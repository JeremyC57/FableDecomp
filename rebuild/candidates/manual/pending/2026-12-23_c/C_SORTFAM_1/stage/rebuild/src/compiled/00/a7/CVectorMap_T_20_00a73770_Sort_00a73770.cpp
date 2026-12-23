// CVectorMap<CCharString, C3DHelperPoint, CCompareString<C3DHelperPoint> >::Sort() -- sort the map's pairs by name and clear the Dirty flag
// Leaf: ?Sort@?$CVectorMap@VCCharString@@VC3DHelperPoint@@V?$CCompareString@VC3DHelperPoint@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A73770, 25 bytes, thiscall, no arguments.
// Identity: the symbol is in FableWin.pdb (lib_physics_mesh_2.obj), and Ego_d.pdb has the function. The element type is that of the
//   callee, std::sort over pair<CCharString, C3DHelperPoint> (20 bytes) 0x00A735A0. The catalog's CGuiVarTransferBool::TransferToGui was
//   propagated across byte-identical CVectorMap::Sort bodies.
// Layout: Ego_r.pdb CVectorMap, the STLport vector at +0x0, the empty Compare at +0xC, Dirty at +0xD (engine/CVectorMap.h).
// Form: explicit instantiation of the shared header's inline body, as 0x004CD650.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32
#define FABLE_RETAIL_STRING_PAIR_ORDER_PASS33
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#include "fable_string.h"
#include "engine/CSymbolMap.h"
#include "engine/C3DHelperPoint.h"
template void CVectorMap<CCharString, C3DHelperPoint, CCompareString<C3DHelperPoint> >::Sort();
