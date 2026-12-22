// NInventory::CItem::IsSameItemTypeAsDefIndex(long defIndex) const -- whether this stack holds items of the given definition index; an empty stack never matches
// Leaf: ?IsSameItemTypeAsDefIndex@CItem@NInventory@@QBE_NJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BC450, 24 bytes: cmp dword ptr [ecx+4],0 ; jne L ; xor al,al ; jmp R ; L: mov edx,[esp+4] ; xor eax,eax ; cmp edx,[ecx] ; sete al ; R: ret 4
// Name: Ego_r.pdb 0x0061F2D6 + FableWin.pdb 0x0235F53C.
// TU (strong-copy rows, 2026-12-22): Option S, one compiland with 0x005C150B, whose file holds the body; this row adds no code. Both PDBs put the two in tc_inventory_base.obj. Was landed on a made-up CItem_Methods.
#include "../src/compiled/00/5c/CIsSameItemType_operator_005c150b.cpp"
