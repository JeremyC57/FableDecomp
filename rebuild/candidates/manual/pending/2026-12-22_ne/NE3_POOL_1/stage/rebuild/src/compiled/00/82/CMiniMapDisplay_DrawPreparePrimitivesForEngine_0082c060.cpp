// CMiniMapDisplay::DrawPreparePrimitivesForEngine(const CEnginePrimitivePrepareInfo&, const C2DBoxF&, unsigned char, bool) -- draw the map
// Leaf: ?DrawPreparePrimitivesForEngine@CMiniMapDisplay@@QAEXABVCEnginePrimitivePrepareInfo@@ABVC2DBoxF@@E_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0082C060, 5 bytes: `jmp 0082BE60` (tail call with the same arguments).
// Both PDBs name it and the callee DrawMap (protected); the landed caller NPlayerGui::CDrawMiniMap::Draw 0x00648820 binds this name.
#define FABLE_RETAIL_CMINIMAPDISPLAY
#define FABLE_RETAIL_CMINIMAPDISPLAY_DRAWAPI_PASS26
#define FABLE_RETAIL_CMINIMAPDISPLAY_DRAWMAP
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CMiniMapDisplay.h"

void CMiniMapDisplay::DrawPreparePrimitivesForEngine(const CEnginePrimitivePrepareInfo& info, const C2DBoxF& box, unsigned char alpha, bool front)
{
    DrawMap(info, box, alpha, front);
}
