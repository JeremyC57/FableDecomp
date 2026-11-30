// Leaf: ?GetImpassabilityFactorAround@CWorldMap@@QBEXABVC3DVector@@AAV?$vector@MV?$allocator@M@std@@@std@@_N@Z
// CWorldMap::GetImpassabilityFactorAround(const C3DVector&, vector<float>&, bool) const -- fill nine impassability factors (0 passable, 1 blocked) for the world-map block under a position and its eight neighbours
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Also: the local C2DCoordI removed too (engine/C3DVector.h includes engine/C2DCoordI.h, Ego_r TPI 0xa59e: public long X/Y, size 8).
// Retail: Fable.exe @ 0x0063E3C0, 177 bytes, `ret 0Ch`. PDB ?GetImpassabilityFactorAround@CWorldMap@@QBEXABVC3DVector@@AAV?$vector@MV?$allocator@M@std@@@std@@_N@Z
// Callees: CWorldMap::PeekDefinitionManager() const 0x004FB310 (twice, results unused; it forwards to the component's
// CGameDefinitionManager::Get 0x0044C6B0), memmove 0x00BFEAE6 (the inlined vector clear), _ftol2 0x00BFEA70,
// CWorldMap::IsPosPassable(const C2DCoordI&) const 0x004FCBD0.
// Data: the nine block offsets {-1,-1} {0,-1} {1,-1} {1,0} {1,1} {0,1} {-1,1} {-1,0} {0,0} at 0x01385978 (C2DCoordI[9]).
// Shape: the vector is cleared with the inline erase(begin(), end()) (early-out copy-down) and then written by index
// (retail relies on its capacity); every slot is zeroed before the passability test; with ebx/ebp/esi/edi taken by the
// vector, centre.X, the offset pointer and the index, `this` and the C2DCoordI centre local live in the frame (only
// its Y is ever stored); the bool argument is unused.
// NF556 (2026-11-30): onto engine/CWorldMap.h (FABLE_RETAIL_CWORLDMAP_IMPASSABILITYAROUND declares the const member, line 30, and
//   g_BlockNeighbourOffsets; _ISTHEMEDESTROYABLE the protected PeekDefinitionManager) with the shared STLport vector<float>: self Ego_r + FableWin
//   ?GetImpassabilityFactorAround@CWorldMap@@QBEXABVC3DVector@@AAV?$vector@MV?$allocator@M@std@@@std@@_N@Z (was the row-local CFloatVector).
#include <string.h>
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_IMPASSABILITYAROUND
#define FABLE_RETAIL_CWORLDMAP_ISTHEMEDESTROYABLE
#include "engine/C3DVector.h"
#include "engine/CWorldMap.h"
#include "engine/CGameDefinitionManager.h"

void CWorldMap::GetImpassabilityFactorAround(const C3DVector& pos, std::vector<float>& factors, bool navigation) const
{
    PeekDefinitionManager();
    PeekDefinitionManager();
    factors.clear();
    C2DCoordI centre((long)pos.X, (long)pos.Y);
    for (long i = 0; i < 9; ++i)
    {
        factors[i] = 0.0f;
        if (!IsPosPassable(C2DCoordI(g_BlockNeighbourOffsets[i].X + centre.X, g_BlockNeighbourOffsets[i].Y + centre.Y)))
            factors[i] = 1.0f;
    }
}
