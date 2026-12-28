// CHeightMap::SetSizeZAt(const C2DCoordI& pos, float size) -- the height of one cell, held between 0 and 2048 - 1e-4
// Leaf: ?SetSizeZAt@CHeightMap@@AAEXABVC2DCoordI@@M@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00825440, length 96 bytes.
// Floats 0x0122DEDC (0.0f), 0x012724C0 (2048.0f), 0x0129BA3C (1e-4f). Shape: `fcomp ; test ah,5 ; jp` for the zero test, the limit left on the stack for `fcomp st(1) ; test ah,41h ; je`, the index by `imul` and `lea eax,[eax+eax*2]`, `ret 8`.
// The body stands in engine/CHeightMap.h: FableWin.pdb has it in height_map.hpp, lines 298-304, and CMap::ApplyScriptedMapBrushUpdate 0x008203A0 expands it. Private in the PDBs.
#define FABLE_RETAIL_CHEIGHTMAP_SETSIZEZAT
#define FABLE_RETAIL_CHEIGHTMAP_SETSIZEZAT_INLINE
#define FABLE_RETAIL_CHEIGHTMAPCELL
#define FABLE_RETAIL_C2DBOXI
#include "engine/CHeightMap.h"

namespace {   // Fidelity: scaffolding, not retail (emits the inline body as the pick-any COMDAT that CMap::ApplyScriptedMapBrushUpdate 0x008203A0 has too)
// An explicit instantiation may name a private member; nothing calls Address().
template <void (CHeightMap::*Member)(const C2DCoordI&, float)> struct EmitPrivateMember {
    static void Address(void (CHeightMap::**out)(const C2DCoordI&, float)) { *out = Member; }
};
template struct EmitPrivateMember<&CHeightMap::SetSizeZAt>;
}
