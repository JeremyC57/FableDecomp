// CMap::GetGroundSizeZAt(const C2DCoordI& pos) -- the height of the game map cell at pos (rows stored top-down: (maxY - y) * (width + 1) + x)
// Leaf: ?GetGroundSizeZAt@CMap@@IBEMABVC2DCoordI@@@Z
// Signature: protected and const in both PDBs (Ego_r.pdb 0x0067A620, FableWin.pdb), CWorldMap is a friend.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00820080, length 42 bytes.
// Shape: the row count's `inc esi`, the 12-byte cell index through `lea eax,[eax+eax*2]`, `fld dword ptr [ecx+eax*4]`, `ret 4`.
class CHeightMapCell { public:                           // engine/CHeightMapCell.h: 12 bytes
    float         Height;                          // +0x00
    unsigned char EngineThemePaletteIndex[3];      // +0x04
    unsigned char EngineBlend[2];                  // +0x07
    unsigned char NavFlags0 : 1;                   // +0x09 bitfield group
    unsigned char NavFlags1 : 1;
    unsigned char NavFlags2 : 1;
    unsigned char CameraPassable : 1;
    unsigned char NavFlags4 : 4;
    unsigned char _pad0a[2];
};
struct CGameMapGrid {                              // the game map's cell grid (+0x1a7c of CMap)
    unsigned char   _pad[0x10];
    CHeightMapCell* m_pCells;                      // +0x10
    unsigned char   _pad14[0x1f0];
    long            m_width;                       // +0x204 (cells per row minus one)
    long            m_maxY;                        // +0x208 (rows are stored top-down)
};
class C2DCoordI { public: long X; long Y; };
class CMap { public:
    unsigned char _pad[0x1a7c];
    CGameMapGrid* m_pGameMapGrid;                  // +0x1a7c
protected:
    float GetGroundSizeZAt(const C2DCoordI& pos) const;
};

float CMap::GetGroundSizeZAt(const C2DCoordI& pos) const
{
    CGameMapGrid* grid = m_pGameMapGrid;
    return grid->m_pCells[(grid->m_maxY - pos.Y) * (grid->m_width + 1) + pos.X].Height;
}