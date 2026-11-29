# HP7 (2026-11-29): CScriptThing wrappers, local-model port pilot, add-only declarations

## Setup
- Sandbox: `work/root` / `work/root_head` / `work/root_d3` (repo symlinks; rebuild/include -> `work/inc_new` (= HEAD),
  `work/inc_head` (copy of the repo tree at start, `work/inc_head.sha1`; rechecked equal to the repo at hand-back), `work/inc_d3`
  (HEAD + the item 3 headers)). HP6's tools copied into tools/ with agentHP6 -> agentHP7 (no hard-coded HP6 path is left).
- New tools (docstrings): `respell_cst.py`, `cst_wrappers.py`, `gen_cst_pickany.py`, `gates_cst.py`, `splitpay.py`, `srcs.py`,
  `pkdiff.py`, `vt7.py`, `comdat_hash.py`, `oldspell_census.py`, `census_binds.py`, `t3match.py`, `cppcmp.py`, `pick_pilot7.py`,
  `gen_port.py` (item 2 generator, extends gen_madeup.py), `gen_madeup7.py` (HP6's generator with a header-root switch),
  `gen_decls.py` (item 3), `mkunit7.py`. HP6's `census_madeup.py` and `gates_cst.py` gained a ctor rule / a self DEF rule.
- Every compiled source passed a clang precheck (or, for two tests failing only on `_assert`, cl /Zs, D1) in an earlier call after
  its lock (`evidence/pre/`). One heavy VC7.1 job at a time; every grade under `timeout 900`. No sleep, no git, nothing written in
  the repo, no `__asm` / `naked` / `_emit` anywhere. Departures: RULINGS_NEEDED Q8.

## Item 1: the CScriptThing wrappers (RHP6-1) -> `UNITS/cst_wrap_a` (32), `UNITS/cst_wrap_a_selves` (3), `UNITS/cst_wrap_t3` (7, HELD)
- **Probe (3 rows: 0x00D16570, 0x00D45060 with /d2inlT53, 0x00F0EDA0 multi-line):** `PImp.Data->X(` -> `PImp->X(` in the in-TU inline
  wrapper only: leaf raw-equal (517 / 3439 / 230 B), every respelled copy EQ at its slot (fncmp, 17 B).
- **Scale (one batch, 37 rows, 52 wrappers, `tools/respell_cst.py`):** 33 turned EQ at once; 4 (0x00D17090, 0x00DA2860, 0x00DE81B0,
  0x00F061E0) had the inverted shape and stayed NEQ at the jcc; the tool now also takes the EQ copies' order (Q4) -> EQ, leaf equal.
- **Selves (RHP5-9):** 0x004AAAF0 / 0x004AAB10 / 0x004AAB30 / 0x004AABB0 / 0x004AABF0 in HP6's 0x004AABD0 form (`gen_cst_pickany.py`):
  MATCH, strict HEADER_POLICY -> MATCH, strict-leaf (LANDVERIFY_STRICT_LEAF=1 + STRICT_HEADERS=1) MATCH PASS.
- **Gates (all 42, `evidence/GATES_CST.tsv`: 42 ACCEPT):** land grades PASS both sides; strict HEAD v new 37 same, 5 better, 0 worse;
  leaf raw-equal; UND delta empty; DEF delta = only `??C` operator-> added pick-any (census rows; Q3) or old self -> pick-any PDB self +
  the ?A0x scaffolding helper (selves); bodies differ only in the respelled wrappers.
  pk_all HEAD v new with the slot addresses (`evidence/PK_ITEM1.tsv`): 52 NEQ -> EQ, 0 new NEQ, 0 reach flips, 40 NEQ copies of other
  names unchanged (HEAD debt). `??_7`/`??_R` definers identical HEAD v new (67 lines; planted `??_7IDirect3DDevice9` flags).
  R499-2: relocation pairs unchanged for all 42 (`pairs_same`). Whole-set link (42 rows + 7 EQ-form census rows + 0x004AABD0 + the
  pilot): HEAD 4 duplicates -> new 1 (the known `??1CScriptThing` HEAD debt), 0 added; planted control +1.
  Tracker (`evidence/tracker/hp7.tsv`): the 5 selves rtti_identified -> agree_pdb, 0 new splits.
  Old spelling (RHP6-2): no table line binds any slot; compiled census of the 76 lockable rows that name S and M (or T and IsSet)
  -> none binds any target (`evidence/CENSUS_COMPILED.tsv`; planted target control flags). Table: no binder line changes.
- **Census completeness:** HP5's 45-row list missed 0x00E0D210 (two PImp.Data wrappers). Its HEAD source fails clang outside toolchain
  headers, so it is not compiled (Q2); it holds 0x004AAAF0 / 0x004AAB30 together with the five T3-named rows (Q1).
- **More copies (in-class form):** 7 landed rows model CScriptThing locally with in-class MsgIsKilledBy / MsgIsHitBy bodies
  (0x00E04F10, 0x00DA7830, 0x00D16D00, 0x00D16920, 0x00E2E520, 0x00DBE4E0, 0x00E503D0): they may emit copies of 0x004AAAF0 / 0x004AAB30's
  names, so those two selves also need pk over these rows (another reason cst_wrap_t3 is held). None defines MsgIsUsedBy /
  ...WithProjectileWeapon / MsgExpressionPerformedTo, so cst_wrap_a_selves is unaffected.
- **SELF_SYMBOLS:** cst_wrap_a/SELF_SYMBOLS.tsv is header-only on purpose (no census row's self changes); cst_wrap_t3 lists only its two selves.
- **T3:** 5 census rows are named in 8 T3 lines (address column); 0x00D45060 only in reason text (nf340, not reserved).

## Item 2: the local-model port pilot -> `UNITS/port_pilot` (6 rows, one unit name per row)
See PILOT.md: 6 of 50 (12%) pass every gate; the generator is ready on 31 of the 202 non-pilot rows (15%). Ready: 0x00AC4070
C3DGroup2::SetBoneIndex, 0x004525E9 CCreatureStatsDef::Transfer, 0x00A5F220 CStreamingFontDataBankEntry::IsLoaded, 0x00A753F0
CContainmentVolume::CheckDebug (CATALOG line needed), 0x004DE3AF CShopItemDef::Transfer, 0x00B23670
CIEngine::AllocateTextureFromEngineResourcePools. Tests unchanged (self-contained mirrors; each new grade runs them).
The pilot is under 60%, so the brief's scale did not trigger; under R499-1 the 31 generator-ready non-pilot rows were compiled as
one batch: all 31 pass every object gate, 8 hold on the census, **23 ready** in `UNITS/port_scale` (PILOT.md, scale section).

## Item 3: add-only declarations -> `HEADERS/` (8 headers) + `UNITS/decl_port` (10 rows, one unit name per class)
- `gen_decls.py` over the 204 NOT_DECLARED rows: 104 declarations generated (77 VIRTUAL held: a new virtual moves the vftable of
  every opting TU; 22 CLASS_BODY_NOT_FOUND; 1 SPECIAL). The ports ran through gen_port.py (11 ready) and HP6's generator (0 ready of
  18 that include the header). 11 compiled: all PASS; 0x00AC41D0 holds (STL chain copies, DEBT); 10 pass every gate.
- The handed-back tree is trimmed to those 10 (8 headers, `evidence/DECLS_FINAL.tsv`); pin_asserts pinned 7; equiv_check copy v copy
  over the 2,054-row closure: 0 differ, planted typedef flags 1,006; the new item 1 / 2 row texts preprocess the same under it
  (`tools/cppcmp.py`). The 10 rows were regraded against the trimmed tree: non-strict and strict MATCH / RELOCATION_MATCH PASS both
  sides; leaf raw-equal; DEF delta old -> PDB self; pairs unchanged; no `??_7` definers; link 0 added (control +1); tracker 7 splits
  closed (6 catalog_standin until CATALOG.tsv), 3 narrowed (binders on stand-in spellings: NAME_FIXES.tsv), 0 new splits.
- No new header file, so no static all-rows header-policy run.

## For the coordinator
1. Land HEADERS/ (8 engine headers, add-only + 7 pins) with `UNITS/decl_port`; then `UNITS/cst_wrap_a` before `UNITS/cst_wrap_a_selves`;
   `UNITS/port_pilot`, `UNITS/port_scale`. `UNITS/cst_wrap_t3` waits for Q1 / Q2.
2. CATALOG.tsv (17 rows x 2 fields), NAME_FIXES.tsv (4), DEBT.tsv (128 lines by class), TABLE_CHANGES.tsv empty, DESCRIPTIVE.tsv empty.
3. **Locks held by HP7 (177, LOCKS.txt):** census-only (compiled HEAD for the old-spelling census or link set; release first):
   00412d20 0042d191 0049d910 004aaad0 004aab50 004aab70 004aab90 004aabd0 004aac80 004aadc0 004aade0 004aae00 004aae20 004aae40 004aae60 004aae80 004aaea0 004aaec0 004aaf00 004aaf20 004aafa0 004aafc0 004ab020 004ab080 004ab110 004fb4d0 004fcbb0 00578df1 005925ca 005925db 0059299d 005929df 0059aa21 005b16ff 005ba50e 005ba539 006621a0 006d65c0 00799120 0079dcb0 007fec10 008b0690 008c5c60 00917ad0 00919000 00919020 00929e80 00946630 00946650 0096cb20 009d68a0 009e9c60 009f1730 009fbf50 009fc440 00a0be10 00a5d7a0 00a63550 00a66850 00a66b00 00a6c170 00b9d650 00bdc4f0 00c1df30 00c31960 00c39ef0 00c3a0f0 00c3a2f0 00c3a500 00c3a6e0 00c463c0 00c49640 00c6de60 00c9cfd0 00cfe030 00d64080 00d66f50 00d8f040 00dee2e0 00e13310 00e20210 00e50910 00f36ee0 00f36f10 
   Held rows (compiled, not ready): 00edc980 00edcb80 00f09950 00e6ad20 00e9dc80 004aaaf0 004aab30 00e0d210 0042d9d0 009f2e50 00ac41d0 006334f0 0083e1b0 009f16d0 0049d910 004ddb66 00633400 007e33a0 00929e80 009f1750 009f8b10 00a63140.
   Unit rows: the rows.txt of each UNITS/ dir. Neighbour agent is now NF502.

## Tracker, final (all 82 changed rows in one dry run, `evidence/tracker/hp7f.*`)
- Baseline and dry run both computed at 14:44, after the coordinator's fold_list.tsv, datum_witnesses.tsv and reloc_bindings.tsv
  (+79 lines) commits (the sandbox links those files; REPO_STABLE across the run). The earlier per-item runs (hp7, hp7d) predate
  them; hp7s straddled the reloc_bindings change (REPO_CHANGED) and is superseded by hp7f.
- 45 addresses move: 18 rtti_identified -> agree_pdb, 9 split_fixable -> agree_pdb, 14 split_fixable -> catalog_standin (the
  CATALOG.tsv lines), 4 narrowed (0x00A67440 / 0x00A67450 / 0x00B59750 binders: NAME_FIXES; 0x00686870 CTCBase::OnInitialActivate:
  other rows bind derived-class stand-ins). **0 new splits.** None of the 45 is among the 42 MOVES.tsv addresses of the nf501 table
  landing. The spec includes the held rows (0x0042D9D0, the cst_wrap_t3 rows); the census rows' selves do not change.
- R499-2 callee check: every relocation pair (code and data, reloc_identity.check, the grader's mapping) of every new object equals
  HEAD's (mkspec `pairs_same` for all 82), so no new binding exists to check.

## Reply to the coordinator note (HEAD moved)
- The final tracker baseline (hp7f) was recomputed after all three commits (fold_list.tsv, datum_witnesses.tsv, reloc_bindings +79);
  none of my 45 moving addresses is in nf501's 42 MOVES; 0 new splits.
- The callee check used reloc_identity.check (the grader's mapping, data references included), not nf.py xr: pairs equal HEAD v new
  for all 82 rows.
- CTCBase 0x00686850 / 60 / 70 / 0x006868D0: CTCBase's own vftable 0x0125BE0C lists them at slots 4 / 5 / 6 / 12, which are exactly
  engine/CTCBase.h's OnCreate / InitialActivate / OnInitialActivate / Copy slot comments; the binder spellings tracked at 0x00686870
  are derived-class stand-ins (R497-1: not a name source).
- The scale rows' texts (s_new) preprocess the same under the item 3 tree (cppcmp 31 SAME), as do the item 1 / 2 rows.
