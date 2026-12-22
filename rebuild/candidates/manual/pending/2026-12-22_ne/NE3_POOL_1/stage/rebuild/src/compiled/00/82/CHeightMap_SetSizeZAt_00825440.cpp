// CHeightMap::SetSizeZAt(const SCell* cell, float size) -- clamp the size into [0, 2048 - 1e-4] and store it as the first float of the cell record at ((rows - cell->y) * (columns + 1) + cell->x) in the 12-byte cell array at +0x10
// Leaf: ?SetSizeZAt@CHeightMap@@AAEXABVC2DCoordI@@M@Z
// Naming wave 18: the shared const float 1e-4f at 0x0129BA3C is ?DELTA_NOTIONAL_ZERO@@3MB (raw Ego_r public + typed data record; was EPSILON).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00825440, length 96 bytes.
// Floats 0x0122DEDC (0.0f), 0x012724C0 (2048.0f), 0x0129BA3C (1e-4f). Shape: `fcomp ; test ah,5 ; jp` for the zero test, the limit left on the stack for `fcomp st(1) ; test ah,41h ; je`, the index by `imul` and `lea eax,[eax+eax*2]`, `ret 8`.
// Model: the shared engine/CHeightMap.h (Cells +0x10, SizeX +0x204, SizeY +0x208); private in both PDBs.
#define FABLE_RETAIL_CHEIGHTMAP_SETSIZEZAT
#define FABLE_RETAIL_CHEIGHTMAPCELL
#define FABLE_RETAIL_C2DBOXI
#include "engine/CHeightMap.h"
extern const float g_maxSize_012724c0;            // 0x012724C0 (2048.0f)
extern const float DELTA_NOTIONAL_ZERO;           // 0x0129BA3C (1e-4f)

inline void CHeightMap::SetSizeZAt(const C2DCoordI& pos, float size)
{
    float value;
    if (size < 0.0f) {
        value = 0.0f;
    } else {
        float limit = g_maxSize_012724c0 - DELTA_NOTIONAL_ZERO;
        value = size > limit ? limit : size;
    }
    Cells[(SizeY - pos.Y) * (SizeX + 1) + pos.X].Height = value;
}

namespace {   // Fidelity: scaffolding, not retail (emits the inline body as the pick-any COMDAT that CMap::ApplyScriptedMapBrushUpdate 0x008203A0 has too)
// An explicit instantiation may name a private member; nothing calls Address().
template <void (CHeightMap::*Member)(const C2DCoordI&, float)> struct EmitPrivateMember {
    static void Address(void (CHeightMap::**out)(const C2DCoordI&, float)) { *out = Member; }
};
template struct EmitPrivateMember<&CHeightMap::SetSizeZAt>;
}
