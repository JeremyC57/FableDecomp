// CCountedPointer<std::vector<NInventory::CItem> >::DeleteData(void* data) -- the per-type deleter stored in the counted-pointer block: destroy the item vector and free it (null-tested `delete`)
// Leaf: ?DeleteData@?$CCountedPointer@V?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005C281C, 21 bytes, static `__fastcall` (data in ecx): `push esi ; mov esi,ecx ; test esi,esi ; je ;
//   call 0x005C1E30 ; push esi ; call operator delete ; pop ecx ; pop esi ; ret` (size TU). Not called: its address is stored in the
//   CCPPointerInfo block by CCountedPointer<vector<NInventory::CItem> >::Reset 0x005C29CE (`mov [eax+4],0x5C281C` at 0x005C29F4), whose
//   landed row already binds this spelling here.
// Respell (agent DEF41, 2026-12-07; T3 nf303 binders): was the made-up ?OnDie@CTCMapwho@@QAEXXZ (row-local CTCMapwho, a char-sized
//   stand-in) whose destructor call bound the made-up @FableH1_5c281c_005c1e30@4. The name is Ego_r.pdb + FableWin.pdb
//   ?DeleteData@?$CCountedPointer@V?$vector@VCItem@NInventory@@...@@SIXPAX@Z; the body is engine/CCountedPointer.h's
//   `delete static_cast<T*>(data)` (the landed 0x00BB6330 recipe). ~vector<NInventory::CItem> (0x005C1E30) is out of line in this TU: an
//   explicit-specialization declaration (the 0x005BFA8E / 0x005BFB96 form), so the call binds its landed STLport self.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CCountedPointer.h"
namespace std {
template<> vector<NInventory::CItem>::~vector();
}

template void FABLE_FASTCALL CCountedPointer<std::vector<NInventory::CItem> >::DeleteData(void*);
