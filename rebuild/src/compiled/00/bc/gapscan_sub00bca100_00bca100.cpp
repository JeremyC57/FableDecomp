// CEngineDynamic3DResourceManager<CEngineDynamic3DResource<CVertexBufferWin32,3> >::GetTotalBytesAllocated() const -- TotalMemAllocated (+0x0C)
// Leaf: ?GetTotalBytesAllocated@?$CEngineDynamic3DResourceManager@V?$CEngineDynamic3DResource@VCVertexBufferWin32@@$02@@@@UBEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BCA100: `mov eax,[ecx+0Ch] ; ret` (slot 0 of the RTTI vftables of the manager 0x012A69DC and of
//   CEngineVertexBufferPool 0x012A69EC; GetTotalBytesFree 0x00BCA110 is slot 1, landed).
// Name evidence: FableWin.pdb 0x02EC64B0 (one PDB) (the spelling above); retail symbol map tier P1 (vt, cdx). Was the shared made-up
//   stand-in `?Get@T@@QAEHXZ` (136 definers: group-1 collision).
// Class: engine/CEngineVertexBufferPool.h (declares the template and its members: AllocCount +4, FreePoolMem +8, TotalMemAllocated +0x0C);
//   the template body below and its explicit instantiation for the one retail argument, as the landed sibling 0x00BCA110.
#include "engine/CEngineVertexBufferPool.h"

template <class T> long CEngineDynamic3DResourceManager<T>::GetTotalBytesAllocated() const
{
    return TotalMemAllocated;
}
template long CEngineDynamic3DResourceManager<CEngineDynamic3DResource<CVertexBufferWin32, 3> >::GetTotalBytesAllocated() const;
