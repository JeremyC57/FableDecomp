# runs/sg (DEF23): ruling 2 of landing_def22_er -- 0x0047E196 CTCInGameMenu::SaveGame stops defining vector<CComponent*>::erase

Worktree HEAD 09e414abce. No header changed (HEADERS/ empty; ppcheck `same`).

- The row defined `vector<CComponent*>::erase(iterator)` as a non-inline explicit specialization: a strong definition of
  ?erase@?$vector@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@QAEPAPAVCComponent@NUISystem@@PAPAV34@@Z
  (pk HEAD: `strong`, EQ 35 / 35). It is removed; FABLE_RETAIL_STLP_VECTOR_ERASE_OUTOFLINE (already defined by the row) keeps the call out
  of line as a declaration, and the body is the shared stlport/fable_containers.h erase explicitly instantiated by its owner row 0x00485468
  (runs/er of DEF22; reloc_bindings binds the symbol there, witness 0x0057846F; retail call 0x0047E31D -> 0x00485468, evidence/retail_calls.txt).
  FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE stays defined (unused by the target now; dropping it is not needed for the bytes).
- Target bytes unchanged: strict RELOCATION_MATCH PASS (HEAD the same), pk NEQ 2 = HEAD 2 (the same `operator new` placement and
  `_List_iterator_base` copies, not leaf-referenced); the object now has no `strong` COMDAT-less symbol at all (pk strong column empty);
  list<CActionParam*>::_M_create_node / insert, the other two row-local specializations, are pick-any COMDATs (EQ 26 / 37), so they cannot
  collide.
- Link (evidence/LINK.txt, VC7.1 3077 link.exe; objects with catalog flags): HEAD {0x0047E196, 0x00485468, 0x0053B321, 0x0057846F} gives
  LNK2005 x2 and LNK1169; new, same order, 0 LNK2005, keeps the owner's 35-byte copy; reversed keeps 0x0053B321's 43-byte copy (a link-order
  matter for the 0x0053B321 copy, not this row).
- vtgate2 (evidence/VTGATE2.txt): GATE2 BAD at HEAD and new, identical (the ??_E slots of ??_7CActionParam / ??_7CActionParamSLONG emitted by
  the row's CActionParamSLONG use): pre-existing, untouched by this run. relsym 0 problems.
- No table change, no self change, no move (EXPECTED_MOVES empty). land_check pre: claim line only; rest PASS.
