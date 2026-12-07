// std::__copy<NInventory::CCategory*, NInventory::CCategory*, int>(first, last, result, const random_access_iterator_tag&, int*) -- STLport 4.6 random-access copy of inventory categories (44-byte elements assigned through CCategory::operator= 0x006255B0): counted forward copy, returns the advanced result
// Leaf: ??$__copy@PAVCCategory@NInventory@@PAV12@H@std@@YIPAVCCategory@NInventory@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00625820, 67 bytes, `__fastcall` (first in ecx, last in edx, result + tag reference +
//   null distance pointer on the stack, `ret 0Ch`). Caller: CTCInventoryQuests::InitialiseQuestCardList 0x00621A20 (the Categories
//   copy), whose landed row binds this STLport spelling here.
// Retail shape: `push esi ; mov esi,ecx ; sub edx,esi ; (divide by 44: imul 0x2E8BA2E9, sar 3) ; test eax,eax ; jle Z ; push ebx ; push edi ;
//   mov edi,[result] ; mov ebx,eax ; L: push esi ; mov ecx,edi ; call 0x006255B0 ; add esi,0x2c ; add edi,0x2c ; dec ebx ; jne L ;
//   mov eax,edi ; pop edi ; pop ebx ; pop esi ; ret 0Ch ; Z: mov eax,[result] ; pop esi ; ret 0Ch` (/O2 TU).
// Port (agent DEF41, 2026-12-07; T3 nf374): the row-local CElement44_006255b0 / SRandomAccessIteratorTag stand-ins and the made-up free
//   ?Copy_CElement44_006255b0_00625820@@ self are replaced by stlport/fable_containers.h's _algobase.h random-access __copy, explicitly
//   instantiated over engine/CCategory.h's NInventory::CCategory (FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22, retail 0x2C
//   layout; the out-of-line operator= by FABLE_RETAIL_CCATEGORY_ASSIGN_DECL), so the element assignment binds
//   ??4CCategory@NInventory@@QAEAAV01@ABV01@@Z (0x006255B0's self) instead of the made-up ??4CElement44_006255b0@@QAEAAU0@ABU0@@Z.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CCATEGORY_ASSIGN_DECL
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CTCBase.h"
#include "engine/CCategory.h"

namespace std {
template NInventory::CCategory* __fastcall __copy<NInventory::CCategory*, NInventory::CCategory*, int>(NInventory::CCategory*,
    NInventory::CCategory*, NInventory::CCategory*, const random_access_iterator_tag&, int*);
}
