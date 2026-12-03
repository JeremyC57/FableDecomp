# park50 continuation landing (2026-12-03): new row 0x00EB5750 DoAskingHeroToTalkToAssassin

Hand-back: `pending/2026-12-03_park50_continuation/PRED/NEWEB/` (porter P50PRED; account B held the row in park50 on a leaf-referenced
NEQ ~CScriptGameResourceObjectMovieBase copy). Ruling RT-P50PRED-3 confirmed by the coordinator (`RULINGS_TAKEN_P50PRED.md`).

- 0x00EB5750 `NScript::CV_MurderTwistFinalScript::CMurderTwistAssassinGuard::DoAskingHeroToTalkToAssassin`: RELOCATION_MATCH strict, test
  PASS on the engine headers. The declaration-only CCountedPointer<CScriptGameResourceObjectMovieBase> dtor specialization moves out of the
  row into an add-only header block (engine/CScriptGameResourceObjectMovieBase.h, FABLE_RETAIL_MURDER_GUARD_MOVIE_PIMP_DECL_P50, used by no
  other source or test).
- Lands under the 2026-11-24 decision (EXTRA_RULES), all four conditions shown in GATES.md: the 25-byte ~MovieBase copy (v 66 at
  0x006E7B80) equals landed 0x00D62480's and 0x00ED8680's at object level; account B's probes (pending/2026-12-02_park50
  research/00eb5750) show no copy-EQ text keeps the leaf; every other leaf-called copy is EQ under both checkers; the row has its
  `// Pick-any:` note and T3 nf340 0x006E7B80 now lists it as an emitter.
- The pick-any ??0 MovieBase / ??1 CWideScreenMagicPauseEntities copies beside NoDuplicates owners 0x006E7B60 / 0x00CBE0B3 are the same
  pre-existing pairs 0x00D62480 and 0x00ED8680 have (definer link set 1 added 0): RN-W2B-2 debt, owner ports queued in PRED/FOLLOWUPS.tsv.

Tracker: exactly 0x00EB5750 None -> agree_pdb (agree_pdb 33,062). Purity genuine.
