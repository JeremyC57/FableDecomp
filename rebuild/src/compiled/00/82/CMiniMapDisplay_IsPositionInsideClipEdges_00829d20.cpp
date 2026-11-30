// CMiniMapDisplay::IsThingAsPosBeingDrawn(const C3DVector& pos) const -- false when an enabled edge (four flags at +0x40..+0x43) excludes the position's Z (+8) or Y (+4) against the mini-map's two edge limits, true otherwise
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00829D20, length 105 bytes (padded to 112).
// Label correction: the catalog "CGameTimeManager::IsDaybreak" is propagated over the byte-identical twin shape; the
// function sits among CMiniMapDisplay methods (0x00829CE0 GetRelativePosOnMap, 0x00829D90 InitialiseMiniMapFileLoading_Region).
// The method name is descriptive (twin of the CTCInventoryMap test @ 0x005FABA0).
// Globals: the Z edge @ 0x01272580, the Y edge @ 0x01272584 (floats).
// Shape: four `if (flag && compare) return false;` tests; `>` gives `test ah,41h ; je`, `<=` gives `test ah,41h ; jnp`.
// Leaf: ?IsThingAsPosBeingDrawn@CMiniMapDisplay@@QBE_NABVC3DVector@@@Z
// NF535 item 4 probe (2026-11-30; F532-10 pattern): the self respelled from the made-up IsPositionInsideClipEdges (in no PDB name set) to its own
//   class's PDB name ?IsThingAsPosBeingDrawn@CMiniMapDisplay@@QBE_NABVC3DVector@@@Z (Ego_r.pdb + FableWin.pdb), the spelling the table binds at this address. Binder 0x00648820.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
#include "engine/C3DVector.h"
extern const float g_miniMapEdgeZ;                 // 0x01272580
extern const float g_miniMapEdgeY;                 // 0x01272584
class CMiniMapDisplay { public:
    unsigned char _pad00[0x40];
    bool          m_clipAboveZ;                    // +0x40
    bool          m_clipBelowZ;                    // +0x41
    bool          m_clipBelowY;                    // +0x42
    bool          m_clipAboveY;                    // +0x43
    bool IsThingAsPosBeingDrawn(const C3DVector& pos) const;
};

bool CMiniMapDisplay::IsThingAsPosBeingDrawn(const C3DVector& pos) const
{
    if (m_clipAboveZ && pos.Z > g_miniMapEdgeZ)
        return false;
    if (m_clipBelowZ && pos.Z <= g_miniMapEdgeZ)
        return false;
    if (m_clipBelowY && pos.Y <= g_miniMapEdgeY)
        return false;
    if (m_clipAboveY && pos.Y > g_miniMapEdgeY)
        return false;
    return true;
}