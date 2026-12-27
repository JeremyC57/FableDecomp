#define FABLE_RETAIL_STLP_VECTOR_INDEX_START
// protected: long __thiscall NInventory::CTCInventoryBase::GetHighlightedItem(void) const
// Leaf: ?GetHighlightedItem@CTCInventoryBase@NInventory@@IBEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BCAE3.
// Name: as in the PDB name sets; the class is the one of the shared header.
#pragma optimize("s",on)
// CTCInventoryBase::GetHighlightedItem  (retail 0x005bcae3)
//
// mov eax, ecx
// mov ecx, [eax+0x20]        ; begin ptr
// cmp ecx, [eax+0x24]        ; end ptr
// je  ret0
// mov ecx, [eax+0x70]        ; highlight index
// imul ecx, ecx, 0x2c        ; * sizeof(element)=44
// add ecx, [eax+0x20]        ; element = begin + idx*44
// jmp element->GetHandle()   ; tail call, __fastcall on element*
// ret0: xor eax,eax ; ret

#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CCATEGORY_GETHIGHLIGHTEDITEM
#include "engine/NInventory_CTCInventoryBase.h"

long NInventory::CTCInventoryBase::GetHighlightedItem() const
{
    if (Categories.begin() == Categories.end()) return 0; const CCategory& c = Categories[SelectedCategoryIndex]; return c.GetHighlightedItem();
}
