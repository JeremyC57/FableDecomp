// std::vector<NInventory::CItem>::`scalar deleting destructor'(unsigned int flags) -- destroy the item vector (the out-of-line ~vector), free it when bit 0 of flags is set, return this
// Leaf: ??_G?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005C1F03, 28 bytes, thiscall, `ret 4`: `push esi ; mov esi,ecx ; call 0x005C1E30 ; test byte [esp+8],1 ;
//   je ; push esi ; call operator delete ; pop ecx ; mov eax,esi ; pop esi ; ret 4` (size TU). No E8 / data reference in retail (an
//   unreferenced compiler-emitted COMDAT kept by the link).
// Respell (agent DEF41, 2026-12-07; T3 nf303 binders): was the made-up free __fastcall
//   ?CLandscapeBackgroundPatch_ScalarDeletingDestructor@@YIPAXPAXHI@Z (catalog _global::ScalarDeletingDtor_005c1f03) whose destructor call bound
//   the made-up ?AutoTinyScalarDestructor_005c1e30@@YIXPAX@Z. The name is FableWin.pdb ??_G?$vector@VCItem@NInventory@@...@std@@QAEPAXI@Z
//   (one PDB: FableWin only). Emitted the way the landed ??_GCItem@NInventory@@ row 0x005C1390 emits its non-virtual class's deleting destructor
//   (NF409; nf86 / nf88 pattern): an explicit destructor call in an internal helper makes VC7.1 emit the ??_G COMDAT, which is the leaf; the
//   helper is scaffolding, not retail. ~vector<NInventory::CItem> (0x005C1E30) is out of line: an explicit-specialization declaration.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/NInventory_CTCInventoryBase.h"
namespace std {
template<> vector<NInventory::CItem>::~vector();
}

namespace {
void EmitItemVectorDeletingDestructor(std::vector<NInventory::CItem>* items)
{
    items->~vector();
}
}
