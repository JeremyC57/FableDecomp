// CCountedPointer::Reset(T* p) -- (CCountedPointer<std::vector<NInventory::CItem> >) drop the current share through ReleaseData, then adopt p with a fresh count block
// Leaf: ?Reset@?$CCountedPointer@V?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@@@QAEXPAV?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005C29CE, 59 bytes (size-optimised TU, odd entry), thiscall, `ret 4`.
// Identity: CCountedPointer<std::vector<NInventory::CItem> >::Reset(std::vector<NInventory::CItem>*) -- proven; evidence: its only caller CTCInventoryBase::OnSerialise 0x005BFD5E resets this+0x78 with a new zeroed 12-byte vector (Ego_r.pdb CTCInventoryBase::SerialisedItems, CCountedPointer<vector<NInventory::CItem> > at +128, retail 8 lower). FableWin.pdb name set holds ?Reset@?$CCountedPointer@V?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@@@QAEXPAV?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@@Z. Family G054 (CCountedPointer
//   Reset bodies; the propagated "CCountedPointer<std::vector<CCharString>>::Reset" is right only for 0x005C1E91).
// Callees: ReleaseData() 0x005C0511 (this instantiation's own COMDAT), operator new 0x00BFEA1A (12-byte count block);
//   DeleteData 0x005C281C (static __fastcall deleter stored in the block).
// Shape: Data is stored before the null test; the block takes Data re-read through `this`; a failed new stores 0.
// Port (agent DEF42, 2026-12-07; F41-1): onto the shared headers -- NInventory::CItem and std::vector<NInventory::CItem> from
//   engine/NInventory_CTCInventoryBase.h / stlport/fable_containers.h (the vb DeleteData 0x005C281C form) in place of the row-local
//   allocator / vector stand-ins; ~vector<NInventory::CItem> declared as an explicit specialization (out of line at 0x005C1E30) and
//   FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA (retail's ReleaseData body: Data zeroed before Info). The TU's pick-any copies of ReleaseData
//   (0x005C0511) and DeleteData (0x005C281C) now read EQ (both NEQ before), and its ??_G of vector<NInventory::CItem> is symeq-identical to
//   0x005C1F03's FableWin self. Leaf bytes unchanged (symeq-identical to the previous source's).
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CCountedPointer.h"
namespace std {
template<> vector<NInventory::CItem>::~vector();
}

template void CCountedPointer<std::vector<NInventory::CItem> >::Reset(std::vector<NInventory::CItem>*);
