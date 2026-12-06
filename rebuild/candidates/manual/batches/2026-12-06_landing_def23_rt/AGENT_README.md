# runs/rt (DEF23, BRIEF_DEF23 scope 3): 0x0042B72B with 0x0042AC52's binder -- the UI-state map's tree constructor pair

Worktree HEAD 09e414abce. No header changed (HEADERS/ empty; ppcheck `same`).

- **0x0042B72B** was `?CTexture_InitEmpty_56bytes@NodeInitOwner_0042b72b@@QAEPAU1@KK@Z` over a row-local node model, its base call the
  made-up `?Allocator_Alloc_56bytes@@YGXK@Z` -> 0x0042AC52 (DEF21 NAME_FIXES: the STLport `_Rb_tree(const less&, const allocator&)` of
  map<unsigned long, NUISystem::CUIState>, the spelling reloc_bindings already binds here, witness 0x0042BF35 = the landed map ctor, its
  only caller at 0x0042BF44). Now an explicit instantiation of the shared stlport/fable_map.h constructor at /Os: VC7.1 keeps the base
  constructor a call (`push [esp+0Ch] ; call` as retail) and inlines _M_empty_initialize. Strict RELOCATION_MATCH PASS, 17 / 17.
- **0x0042AC52** was `?Allocator_Alloc_56bytes@@YIPAPAXPAPAXPAXPBX@Z` (made up, __fastcall emulation): it is the
  `_Rb_tree_base(const allocator&)` of the same tree (`_M_header._M_data = 0; _M_header._M_data = allocate(1)` = `and [esi],0 ; push 38h ;
  call malloc`, the 56-byte node). Explicit instantiation of the shared body at /Os. Strict RELOCATION_MATCH PASS, 10 / 10.
- 0x0042B72B's object also emits the base-ctor COMDAT: symeq-identical to 0x0042AC52's leaf (bd1a35a93061), so EQ once 0x0042AC52 carries
  the spelling; plus the unaddressed EH helper `??1?$_Rb_tree_base@...` and `_M_empty_initialize` (NOADDR, inlined in retail). pk HEAD 0 /
  new 0 NEQ both. relsym 0 problems; no ??_7.
- Names: STLport instances, no PDB name set holds them (DEF21: descriptive-by-library, like runs/er's 0x00485468): spelled as the compiler
  mangles the shared header's instantiation; no DESCRIPTIVE_NAMES line (as er).
- Tests: new behaviour tests printing the registered PassPatterns (`ALLOC_56_PASS`, `LISTNODE_INIT_FAMILY_PASS`).
- TABLE_CHANGES: delete `?Allocator_Alloc_56bytes@@YGXK@Z` -> 0x0042AC52 (witness 0x0042B72B, its only emitter). SELF_SYMBOLS: both
  respelt. relabel.tsv: both catalog names are stand-ins (`Allocator_Alloc_56bytes`, `CTexture_InitEmpty_56bytes`, module _global).
- Retail references (evidence/retail_calls.txt): 0x0042AC52 <- 0x0042B732; 0x0042B72B <- 0x0042BF44.
