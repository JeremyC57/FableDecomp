# runs/vb: the vector<NInventory::CItem> copy constructor 0x005C140E and its sized base constructor 0x005C0932

Two rows, bottom up, strict headers + strict leaf, RELOCATION_MATCH PASS (evidence/GRADES.txt). No header change, no T3 line.

- **0x005C0932** `_Vector_base<NInventory::CItem>(size_t, const allocator&)`: self from the global-CItem spelling (`...UCItem@@...`, a local
  STLport stand-in over engine/CItem.h) to `??0?$_Vector_base@VCItem@NInventory@@...@1@@Z` (template structure; no PDB set has a _Vector_base
  spelling for it; the label already names it). fable_containers.h's sized base constructor, explicitly instantiated; allocate declared as an
  explicit specialization (retail calls 0x005C0436 on the end-of-storage proxy), binding the spelling the table already binds there.
- **0x005C140E** the copy constructor: Ego_r + FableWin `??0?$vector@VCItem@NInventory@@...@QAE@ABV01@@Z`. `FABLE_RETAIL_STLP_VECTOR_BASE_N_DECL_ONLY`
  (calls 0x005C0932's new self) + `FABLE_STLP_OUTOFLINE_UNINIT_COPY` (the 0x005C1F42 form; its pick-any __uninitialized_copy reads EQ at
  0x005C10CC). Both matched on the first compile. The HEAD behaviour tests are self-contained and pass unchanged.
- **TABLE_CHANGES.tsv:** three deletes, each witnessed only by a row ported here (census: no other referencer, evidence/CENSUS.txt):
  `?allocate@?$allocator@UCItem@@@std@@...` (005c0436), `?Initialize@CRetailVector20_005c140e@@...` (005c0932), `?UninitCopy_005c10cc@@...` (005c10cc).
- **Left:** 0x005C2086 (NInventory::CCategory copy constructor) still calls 0x005C140E through the made-up `??0CItemVector@@QAE@ABU0@@Z`
  (NAME_FIXES), so 0x005C140E moves to split_fixable.
- Gates: relsym 0 problems (also against the post-run table, RELSYM_after_tables.txt); pk 0 NEQ, 2 EQ (`operator new(size_t, void*)` and
  __uninitialized_copy); ppcheck same; witness 0 lost. Census (R41-1, 632 rows): no landed object defines either new self, so nothing remaps.
- Tracker: 3 moves (EXPECTED_MOVES.tsv). relabel.tsv: 0x005C140E only (0x005C0932's label is already right).
