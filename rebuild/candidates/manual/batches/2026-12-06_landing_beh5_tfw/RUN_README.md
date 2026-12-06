# runs/tfw (agent BEH5, 2026-12-06): queued name fix land1011bb, 0x0097DCB0 AIAction_PerformActionTargetFaceAndWait -- rename only

land_scripted run dir, 1 row, 1 unit (worktree wt_BEH5, HEAD 6b5c032344; orig/ equals the repo copy). Resubmission of BEH4's runs/tfw in
the form coordinator ruling 1 (BRIEF_BEH5) asks for: **rename only, v00 kept** (R522-7 / C03-2: name and access only).
- **0x0097DCB0** `?AIAction_PerformActionTargetFaceAndWait@CAIStateGroupBase@@QAE?AW4EAIActionReturn@@ABVCCreatureActionBase@@UCIntelligentPointerConstThing@@_N@Z`
  -> `?AIAction_PerformActionTargetFaceAndWait@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@ABVCCreatureActionBase@@V?$CIntelligentPointer@$$CBVCThing@@@@_N@Z`
  (Ego_r.pdb 0x00848A70 + FableWin.pdb 0x02892F40, same mangled name). The row-local stand-in `struct CIntelligentPointerConstThing` is
  renamed to the PDB class: an explicit specialization `template<> class CIntelligentPointer<const CThing>` of the engine/CIntelligentPointer.h
  template with the same members **including the stand-in's `virtual void v00();`**, same ctor / operator= bodies; the method moves under
  `protected:` (Ego_r IAE). A `// Leaf:` line with the full spelling is added (HEAD had none).
- **Pure rename at the symbol level** (evidence/nm_*.txt): every changed object symbol is the old name with `CIntelligentPointerConstThing`
  -> `?$CIntelligentPointer@$$CBVCThing@@@@` (ctors, dtor, operator=, `??_7`, `??_E`/`??_G`, the undefined `?v00@...@@UAEXXZ`) plus the
  self (Q -> I access, U...@@ -> V?$...@@@@ parameter). Leaf raw-equal 674/674, relocation offsets the same (evidence/leafcmp.txt).
- **Debt (recorded per the ruling):** with v00 kept, this object's copy of the pick-any vftable COMDAT `??_7?$CIntelligentPointer@$$CBVCThing@@@@6B@`
  has two slots (the second an undefined `?v00@?$CIntelligentPointer@$$CBVCThing@@@@UAEXXZ`), while retail 0x01237F1C has one slot (0x0048A4F0,
  then 0x01332E44 = the next vftable's locator) and the other landed copies have one. HEAD's `??_7CIntelligentPointerConstThing@@6B@` had the same
  two slots, so nothing gets worse. Fix = a later port of the row onto engine/CIntelligentPointer.h (blocked today: the header template's
  static_cast to CBaseObject needs the real CThing, the row's CThing is a pad model; that port is port_onto_header, not a rename).
- **Binders:** 6 rows name the function (source grep on wt_BEH5: 0x0095E0B0, 0x00960120, 0x00961640, 0x00979F70, 0x0097A630 + the owner);
  the tracker rec at wt_BEH5 lists exactly 2 spellings (the PDB one, witness 0x00979F70, and the self), so no landed binder binds the old one
  and none moves. reloc_bindings.tsv already holds the new self's pair (witness 0x00979F70); no table change. (evidence/census_syms_BEH4_wt_BEH4.tsv
  is BEH4's object census on its worktree, kept for reference; the tracker record is the wt_BEH5 census.)
- Test unchanged (standalone mirror; tests/ empty). No relabel, no descriptive line, no table change, no T3 line.
- Effect: batches/b1 (22 rows) and batches/b2 (PointUpdate) call 0x0097DCB0 by the PDB spelling this run makes the owner define (BEST AFTER tfw).
