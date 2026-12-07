# runs/al: allocator<NInventory::CItem>::allocate 0x005C0436 (DEF44 NAME_FIXES)

One row, strict headers + strict leaf, RELOCATION_MATCH PASS. It is an explicit instantiation of the STLport allocator member (the 0x005C1F1F
header set). The new self is the spelling the table already binds at 0x005C0436 (witness 005c276c), which the landed vector<CItem> rows
0x005C0932 / 0x005C2013 call (plain std spelling, template structure).
- **Census:** no landed object defines a pick-any copy of the std spelling, so no pk change. 0x00493503 also defines the old made-up
  `?allocate@CRetailAllocator_20@@` as its own self, and that is unchanged.
- No table change and no tracker move: 0x005C0436 stays split_unknown because 0x005C10F7 binds `_STLP_alloc_proxy<...>::allocate` there
  (NAME_FIXES).
