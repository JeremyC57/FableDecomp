# runs/sd (DEF23, BRIEF_DEF23 scope 3): the 0x0053CB7F binder onto 0x0042B755 -- the UI-state map's scalar deleting destructor

Worktree HEAD 09e414abce. No header changed (HEADERS/ empty; ppcheck `same`).

- **0x0053CB7F** was `?CLandscapeBackgroundPatch_ScalarDeletingDestructor@@YIPAXPAXHI@Z` (made up; __fastcall emulation of thiscall) calling
  the made-up binder `?AutoTinyScalarDestructor_0042b755@@YIXPAX@Z` -> 0x0042B755. 0x0042B755 is the landed out-of-line
  ~_Rb_tree<unsigned long, pair<const unsigned long, NUISystem::CUIState>, ...> (Leaf = that spelling; reloc_bindings witness 0x0053CD05).
  A thiscall `ret 4` body that calls only that tree destructor and then `operator delete` on flag bit 0 is the compiler-generated
  non-virtual `??_G` of the class whose (implicit, inline) destructor is that tree's: std::map<unsigned long, NUISystem::CUIState>
  (CComponent::States). FableWin.pdb names it: `??_G?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@QAEPAXI@Z`
  (one PDB: FableWin only; ONE_PDB rule). Form: the landed map `??_G` 0x004ADDF0 (a delete-expression in a non-retail helper forces the
  COMDAT), here through the shared stlport/fable_map.h with FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY (the call to 0x0042B755).
- Strict RELOCATION_MATCH PASS; 11 / 11 instructions (evidence/CMP_0053cb7f.txt); pk HEAD 0 / new 0 NEQ; relsym 0 problems; no ??_7.
  Test: new behaviour test printing the registered PassPattern `AUTO_TINY_0053cb7f_TEST PASS`.
- No retail reference to 0x0053CB7F (unreferenced COMDAT, like 0x004ADDF0; evidence/retail_calls.txt).
- TABLE_CHANGES: delete the made-up binder line (witness 0x0053CB7F, its only emitter). SELF_SYMBOLS: a new row (none at HEAD).
  relabel.tsv: `_global::ScalarDeletingDtor_0053cb7f` -> std::map<...>::`scalar deleting destructor' (the 0x004ADDF0 label form).
- EXPECTED_MOVES: measured after us + sg + sd (relabel applied); see the file.
