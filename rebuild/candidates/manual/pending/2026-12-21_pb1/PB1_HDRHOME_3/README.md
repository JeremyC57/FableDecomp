# PB1_HDRHOME_3: Six constructor and destructor rows take the PDB spellings their landed callers already bind, each emitting the body exactly as the caller's own identical pick-any copy compiles it

PB1 link-first hand kit (PDB-named rows, groups 1-2). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/PB1_HDRHOME_3.tsv`, `logs/edits.patch`). Built at 9dab4edc0e. Pre-check at 9dab4edc0e: `KIT_PB1_HDRHOME_3_PRECHECK_PASS` (`logs/precheck.log`); the full gate runs once, at landing.

**Rows (6).** 0x004159A0 `??0CGameEvent@@QAE@XZ` (was `?InitFlags_Field4_26@T@@QAEPAU1@XZ`), 0x0041BF60 `??0CEnginePrimitive2DSprite@@QAE@_KABVC2DBoxF@@W4EEngine2DLayer@@AAVCTexture@@W4EEnginePrimitiveBlendMode@@W4EEngineInterpolationSet@@MMEEEEKABVC2DVector@@6@Z` (was `??0CEnginePrimitive2DSprite@@QAE@_KPBVC2DBoxF@@KPAXKKMMEEEEKPBVC2DVector@@3@Z`), 0x0043FA20 `??0CEnginePrimitive2DSprite@@QAE@_KABVC2DVector@@W4EEngine2DLayer@@AAVCTexture@@W4EEnginePrimitiveBlendMode@@W4EEngineInterpolationSet@@MMEEEEK11@Z` (was `??0CEnginePrimitive2DSprite@@QAE@_KPBVC2DVector@@KPAXKKMMEEEEK11@Z`), 0x0057A545 `??1CCreatureAction_PlayIntoLoopOutOfAnimation@@UAE@XZ` (was `??1CAggregate_0057a545@@QAE@XZ`), 0x00781200 `??0CFirePoint@NFire@@QAE@AAVCThing@@ABVCCharString@@JJJ@Z` (was `??0CFirePoint@@QAE@PAVCThing@@ABVCCharString@@JJJ@Z`), 0x0063EC80 `??0CPlane@@QAE@XZ` (was `?M@C0063ec80@@QAEPAU1@XZ`).

**Headers.** none. Each row is compiled from its copy owner's own declarations (FZ2 decls-only extraction) plus one emitter: an out-of-line construction (`new T(args)`) or destruction (`p->T::~T()`) helper inside `#pragma inline_depth(0)` / `#pragma inline_depth()` (construction scaffold form, coordinator ruling LF7_CTORHOME_1; rule-3 home helper), or an explicit instantiation for a class-template member.

**Recipe (HDRHOME, decls-only form).** For each row the 12-19 link probe named an object holding a pick-any copy of the row's PDB spelling; compiled at HEAD, that copy grades EQ to retail at the row's address. The row takes that object's declarations and emits the same body; its COMDAT is comdat_cmp IDENTICAL to the owner's copy, the row grades MATCH / RELOCATION_MATCH in a HEAD probe and gains no NEQ copy against its HEAD object.
**Home changes (rule 3, scaffold-helper form; copies retired: none, every other copy is identical pick-any).** Each non-template row is a pick-any home of the header-inline ctor / dtor; the helper wraps only the scaffold, never the leaf, and carries a row comment (inline_depth scaffold ruling).
**Row-local models (owner decision EXTRA_RULES b8b2bf130d, 'allow, mark for cleanup').** Where the copy owner's declarations model a class that has a shared header, the row carries that model; each is listed in LOCAL_MODEL_CLEANUP.tsv and marked `// Cleanup:` in the row. Ship with SHIP_HDRMODEL_OK=1.
**Tests unchanged.** The behaviour tests carry self-contained models.

**Link items cleared (9).** wrong bindings fixed: each row's callers bound a non-row pick-any copy of the PDB spelling; the target row now defines it.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (5).** 004159a0 split_fixable -> agree_pdb; 0043fa20 split_fixable -> agree_pdb; 0057a545 split_fixable -> agree_pdb; 0063ec80 split_fixable -> agree_pdb; 00781200 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: Six constructor and destructor rows take the PDB spellings their landed callers already bind, each emitting the body exactly as the caller's own identical pick-any copy compiles it, 6 rows, 5 tracker moves (PB1 kit PB1_HDRHOME_3)`
- Body: `Six constructors and destructors take their PDB names and emit the same bodies their callers already compile. Built at 9dab4edc0e: 5 tracker moves expected (EXPECTED_MOVES.tsv).`
