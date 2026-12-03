# GATES 0x00EB5750 NScript::CV_MurderTwistFinalScript::CMurderTwistAssassinGuard::DoAskingHeroToTalkToAssassin (P50PRED)

Hand-back shape: this folder is a NEW-row hand-back (rows/, tests/, FLAGS.tsv, CATALOG.tsv, DESCRIPTIVE.tsv) plus an add-only
HEADERS_00eb5750.diff (engine/CScriptGameResourceObjectMovieBase.h, one block under the new macro FABLE_RETAIL_MURDER_GUARD_MOVIE_PIMP_DECL_P50,
defined by no landed source or test: grep census 0). Apply the header diff with the row. Graded with HEADERS/ as FABLE_HDR_OVERLAY at
HEAD after the 02:1x landings.

| gate | result |
|---|---|
| vland non-strict / strict | RELOCATION_MATCH / RELOCATION_MATCH, test PASS |
| test (R-WFM4-1) | row text verbatim on the engine headers; script interface slots 7/70/264/370/379 and the entity handle's slots 12/13/26 instrumented through tables; Me is a real CScriptThing; the private method reached through an explicit-instantiation member pointer; independent model; 4608 cases (64 condition sets x spoken x start line x 12 stop points), 1470 spoken lines checked. Negative controls: NextLine wrap 2->3 FAIL (437), heal test inverted FAIL (1320) |
| row-text member definitions | none (the declaration-only CCountedPointer<MovieBase> dtor specialization moved to the header opt-in) |
| purity | genuine (src, test) |
| name_gate | PASS (split_fixable lines are pre-existing; row spelling = landed self) |
| pk_all --leaf (land_check form) | 6 EQ, 3 NOADDR (n, n), 1 leaf-referenced NEQ: ??1CScriptGameResourceObjectMovieBase 25 v 66 at 0x006E7B80 |
| pickany_vs_retail.py | every other copy EQ (??0 / ??1 CWideScreenMagicPauseEntities, ??0 MovieBase, ??0 GROBase); the same single NEQ |
| 2026-11-24 decision (EXTRA_RULES) | (1) the 25-byte copy equals landed 0x00D62480's and 0x00ED8680's HEAD copies (bytes, relocations, pick-any; evidence fdis compare in NOTES); (2) fix-on-record probes: account B research/00eb5750/verification.txt (shared alternative gives a 1434-byte parent) committed in pending/2026-12-02_park50; (3) nothing else NEQ under both checkers; (4) `// Pick-any:` note in the row; T3_PULL adds 0x00EB5750 to the nf340 0x006E7B80 emitter line |
| definer link | set 0 (HEAD definers + 0x00D62480) 2 duplicates (pre-existing: ??0 MovieBase v NoDuplicates 0x006E7B60; ??1 WideScreen v 0x00CBE0B3 / 0x00CBE09A); set 1 added 0; control added 1 (?DoAskingHeroToTalkToAssassin) |
| relocation pairs | 15, all present; no table change |
| tracker | fresh base H2 -> E: 1 move 0x00EB5750 none -> agree_pdb; 0 new or wider splits |
