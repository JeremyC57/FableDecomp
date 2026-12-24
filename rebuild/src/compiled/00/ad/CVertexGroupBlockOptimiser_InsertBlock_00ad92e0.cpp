// CVertexGroupBlockOptimiser::InsertBlock(unsigned long index, unsigned long& added) (private) -- take input block `index` off the remaining list and merge its groups into the current block, counting the groups that were new
// Leaf: ?InsertBlock@CVertexGroupBlockOptimiser@@AAEXKAAK@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AD92E0, length 153 bytes (padded to 160), `ret 8`.
// Callees: CVertexGroupBlock::AddGroup(unsigned long) @ 0x00AD91F0 (catalog "AnimBlockGroup_AddBlock").
// Shape: the block pointer is kept in the dead `index` argument slot; HasGroup and the map's find are expanded.
// Pick-any: ??$_M_find@K@?$_Rb_tree@KU?$pair@$$CBKJ@std@@U?$_Select1st@U?$pair@$$CBKJ@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKJ@std@@@2@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBKJ@std@@@1@ABK@Z -- unreferenced (find has it expanded), comdat_cmp IDENTICAL to the landed emitter 0x00AD9F10's copy (EXTRA_RULES 2026-12-18 pick-any debt); retail's own at 0x005D83B3 was built for size
// Option S thin row: the unit is the row of CVertexGroupBlockOptimiser::AddBlocks, 0x00AD9F10, the caller; both PDBs have the two functions in one object.
//   InsertBlock is an ordinary function there. It is included below with no code of its own.
#include "../src/compiled/00/ad/CVertexGroupBlockOptimiser_AddBlocks_00ad9f10.cpp"
