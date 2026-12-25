// CMap::GetMemoryFootprint() -- the game map grid's footprint (+0x1a7c, 0x008F5EE0) plus the quarter grid's (+0x1a78, 0x006B74B0)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0081E7B0, length 33 bytes.
// Callees: 0x008F5EE0 (on the +0x1a7c grid), 0x006B74B0 (on the +0x1a78 grid). Shape: the first result kept in edi, `add eax,edi`, `ret`.
class CHeightMap {                                 // the +0x1a7c grid
    friend class CMap;
    long GetMemoryFootprint() const;               // 0x008F5EE0 ?GetMemoryFootprint@CHeightMap@@ABEJXZ (private const; Ego_r + FableWin, NF492/NF493)
};
class CGameMap { public:                           // the +0x1a78 grid
    long GetMemoryFootprint() const;               // 0x006B74B0 ?GetMemoryFootprint@CGameMap@@QBEJXZ (Ego_r + FableWin)
};
class CMap { public:
    unsigned char _pad[0x1a78];
    CGameMap*   m_pQuarterGrid;                    // +0x1a78
    CHeightMap* m_pGameMapGrid;                    // +0x1a7c
    long GetMemoryFootprint() const;
};

long CMap::GetMemoryFootprint() const
{
    long footprint = m_pGameMapGrid->GetMemoryFootprint();
    return m_pQuarterGrid->GetMemoryFootprint() + footprint;
}