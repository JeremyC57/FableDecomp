# runs/er (DEF22): 0x00485468 owner respell -- std::vector<NUISystem::CComponent*>::erase(iterator), /Os, 35 bytes

The /Os owner of the one copy 0x0054E980 (runs/fd) gains. Was the stand-in `?erase@?$vector@PAX@std@@QAEPAPAXPAPAX@Z` (row-local
vector<void*>); now an explicit instantiation of stlport/fable_containers.h's erase(iterator) with FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE
(`?__copy_trivial@std@@YIPAXPBX0PAX@Z`, bound at 0x00405BA0, witness 0x00485B6C) + rebuild_abi.h (FABLE_FASTCALL). No header changed.
- Grade: strict RELOCATION_MATCH PASS (evidence/grade_new_st.txt); HEAD strict was LEAF_MISMATCH (the stand-in leaf `erase`).
- Folding check: retail call scan (evidence/retail_calls.txt, address + mnemonic): 5 callers, 0x0047E31D (SaveGame 0x0047E196),
  0x0053B3DC / 0x0053B507 (CList::RemoveChild 0x0053B321), 0x00577A48 (CloseInventoryInternalPC 0x005778CA), 0x0057849A
  (~CTCInventoryExperience 0x0057846F); each landed caller types vector<NUISystem::CComponent*>; reloc_bindings has one line for the address
  (this spelling, witness 0x0057846F) and none for the old spelling. One instantiation.
- pk (FABLE_ROOT = worktree): HEAD 0 NEQ, new 0 NEQ (evidence/pk_*.tsv). relsym 0 problems; ppcheck same; no ??_7 emitted.
- Pre-existing, not this run's: grade WARN RELOC_NAME `__copy_trivial` -> 0x00405BA0 labelled `Std_Move_Backward` (HEAD has the same
  warning; 0x00405BA0's self is the made-up `?Std_Move_Backward@@YIPAXPAX00@Z`, NOTES follow-up).
- EXPECTED_MOVES: 0x00485468 split_unknown -> agree_std. land_check pre stops only at the claim line; rest PASS.
