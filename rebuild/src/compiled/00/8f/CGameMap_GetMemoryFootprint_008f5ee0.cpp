#include "rebuild_abi.h"
// CHeightMap::GetMemoryFootprint @ 0x008f5ee0 (private, const)
// mov eax,[ecx+0x208]; imul eax,[ecx+0x204]; lea eax,[eax*3]; shl eax,2; ret
// Footprint = height * width * 12 bytes per cell.
class CHeightMap { public: char pad00[0x204]; long m_width; long m_height; private: long GetMemoryFootprint() const; };
long CHeightMap::GetMemoryFootprint() const
{
    return (m_height * m_width) * 12;
}
// Naming (NF493, 2026-11-29): self ?GetMemoryFootprint@CGameMap@@QAEJXZ (0x006B74B0 owns CGameMap::GetMemoryFootprint, NF492) -> ?GetMemoryFootprint@CHeightMap@@ABEJXZ (private const, both PDB sets; NF492: width * height * 12 as Ego_r CHeightMap::GetMemoryFootprint with members 4 lower, extent / bracket IN height_map.obj, caller CMap::GetMemoryFootprint is its donor caller). Local model renamed CGameMap -> CHeightMap (R487-1: HEAD modelled a header class).
