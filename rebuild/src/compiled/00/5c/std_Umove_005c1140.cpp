// class NInventory::CItem * __fastcall std::uninitialized_fill_n<class NInventory::CItem *, unsigned int, class NInventory::CItem>(class NInventory::CItem *, unsigned int, class NInventory::CItem const &)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005C1140.
// Leaf: ??$uninitialized_fill_n@PAVCItem@NInventory@@IV12@@std@@YIPAVCItem@NInventory@@PAV12@IABV12@@Z
#pragma optimize("s", on)
#define FABLE_RETAIL_NINVENTORY_CITEM_QUESTFLAG
#include "engine/CItem.h"
#define FABLE_RETAIL_CHUNK_READER_PASS29
#define FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL
#include "stlport/fable_containers.h"
template NInventory::CItem* __fastcall std::uninitialized_fill_n(NInventory::CItem*, unsigned int, const NInventory::CItem&);
