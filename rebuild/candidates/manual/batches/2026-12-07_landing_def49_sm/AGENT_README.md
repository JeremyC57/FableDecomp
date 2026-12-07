# runs/sm (DEF49): R48-2 solved: CSpecialEffectsDef's ctor, ??_G and Transfer on the shared headers; the last map() binder; T3 nf303

Three rows, two header opt-ins (add-only), one T3 line retired.

| row | was | now |
|---|---|---|
| 0x00454629 | `??0CSpecialEffectsDef@@QAE@XZ` (unchanged self) on a row-local model binding the made-up `??0CMember_004533c5@@QAE@XZ` at map() | the implicit ctor of engine/CSpecialEffectsDef.h (one unnamed-namespace `delete new` emitter; strict RELOCATION_MATCH PASS) |
| 0x00454647 | made-up `?CSpecialEffectsDef_scalar_deleting_destructor@@YIPAXPAVCSpecialEffectsDef@@HE@Z` (row-local; binders `?CMember_dtor_004518e1@@` and `?g_vtbl@@3HB`) | `??_GCSpecialEffectsDef@@UAEPAXI@Z` (FableWin.pdb, one PDB): the header-based ??_G emitter, the landed 0x0046EF6B form |
| 0x0045C8C3 | made-up `?Transfer@S@@QAEXPAVCPersistContext@@@Z` (struct S, made-up `?Xfer_0045c8d3@CPersistContext@@`) | `?Transfer@CSpecialEffectsDef@@UAEXAAVCPersistContext@@@Z` (Ego_r.pdb + FableWin.pdb), slot 18; calls the landed `Transfer<CSpecialEffectsStringMap>` 0x0045C8D3 out of line |

## R48-2: what was different
Retail 0x00454647 (/Os, `pop ecx`) expands the implicit `~CSpecialEffectsDef`: `lea ecx,[esi+28h] ; call ~_Rb_tree 0x004518E1 ;
mov ecx,esi ; mov [esi],CDefPointeeBase vftable 0x01230BA0 ; call ~CResource 0x009FC550`, then the delete tail. DEF48's port called
`~CSpecialEffectsDef` out of line (28 bytes).
- **Cause:** engine/CSubDefClassBase.h declares `virtual ~CSubDefClassBase() { }`. Both PDBs mark that dtor `public virtual
  compiler-generated`: Ego_r TPI 0xB319 and FableWin 0xCA72 field lists, read from the llvm-pdbutil type dumps in `$S/w23/agentBEH/pdbq/`.
  So retail's base dtor is implicit.
- Under /Os, VC7.1 does not expand the implicit derived dtor when the extra user-declared inline level is in the chain. With the base
  dtor implicit, it does, byte for byte.
- In both PDBs, `~CDefClassBase` and `~CDefPointeeBase` are user-declared, and `~CSpecialEffectsDef` and `~CSpecialEffectsStringMap` are
  compiler-generated. The header models all four that way already.
- **Header opt-in:** `FABLE_RETAIL_CSUBDEFCLASSBASE_IMPLICIT_DTOR` in engine/CSubDefClassBase.h (DEF set, a base header). There is no
  per-class route: whether the base dtor is declared is the base class's declaration.
  - The existing static assert is pinned at its old line: `FABLE_STATIC_ASSERT_AT(27, ...)`.
  - Default: unchanged (user-declared inline). Whether the implicit form should become the default is RULINGS_NEEDED Q49-1.
- **Pragma placement:** the `/Os` pragma follows the include in both emitter rows. Placed before it, the header's inline
  `??_GCDefPointeeBase` (retail /O2, `add esp,4`, 0x0042D9A0) becomes /Os and reads NEQ.
  - The implicit dtors are defined at their first use (the emitter, after the pragma), so `??_GCSpecialEffectsDef` is /Os as retail.
- engine/CSpecialEffectsDef.h carries DEF48's `FABLE_RETAIL_CSPECIALEFFECTSDEF_DEF_OVERRIDES` (Transfer slot 18, GetSizeofClass slot 20,
  declarations only).

## Tables
- TABLE_CHANGES: 3 deletes, 0 adds. Each replacement spelling is already bound to the same target by another witness:
  - map() by 005cd2a6;
  - `~_Rb_tree` by 005cd2fe;
  - `??_7CDefPointeeBase@@6B@` by 0042d910.
  - FLAGS F49-5: `?g_vtbl@@3HB` is also referenced by six other landed row-local rows (0x004E3210, 0x004E32F9, 0x004EBA84, 0x004E281F,
    0x004E5EEC, 0x004E4552; all store 0x01230BA0) whose only table line is the one deleted here. They need a re-witness or a port
    (the coordinator's call); no new made-up line is proposed.
- The only table line witnessed by these rows that stays, `??_7CSpecialEffectsDef@@6B@ 0123300c 00454629`, is reproduced (witness stage
  1 of 1).
- relabel: 0x00454647 → CSpecialEffectsDef::`scalar deleting destructor' (clears the STANDIN_LEAF warning on the catalog name).
- T3: `T3_PULL.tsv` is the exact nf303 line keyed 0x00454629 (this run ends the three map() binders; F48-2 closed).
- Not handed back:
  - The derived slot lines (`evidence/WITNESS_derived_slot_lines_not_handed_back.tsv`). `??_E` is not landed by practice; the other
    three are self pairs of agree_pdb targets.
  - The leaf-relocation pair `??$Transfer@VCSpecialEffectsStringMap@@@CPersistContext@@..@Z → 0045c8d3`. It binds 0x0045C8D3's
    descriptive (style) self, so it is left to the coordinator (Q49-2; `evidence/WITNESS_derived_hand_line_RULING.tsv`). relsym lists
    it as its one problem.

## Gates (evidence/)
- **Grades:** all three RELOCATION_MATCH PASS non-strict and strict headers + strict leaf. At HEAD all three were HEADER_POLICY under
  strict (GRADES.txt).
- **relsym:** 1 problem, the Transfer<> descriptive self above (RELSYM.txt). **ppcheck:** same ×3 (PPCHECK.txt).
- **pk_all vs HEAD:** 0 new NEQ (`gates.sh`; pk_new_*.tsv).
  - With the run's selves as `--addrs` (PK_ADDRS_SIM.txt), each emitter object has 9 EQ and 0 NEQ, including `??_GCSpecialEffectsDef`
    (EQ 44), `??_GCDefPointeeBase` (EQ 36), map(), `??0CSpecialEffectsStringMap` and the tree set.
  - The gained copies are all EQ or NOADDR.
- **vtgate2 / stock vtmi** (trkrun sandbox with the after tables; VTGATE2_after_tables.txt): GATE2 OK on both emitter objects. 0x0123300C
  has 25 slots, 0 notes; slot 0 `??_G` bytes EQ (44).
- **hdrcheck2** (HDRCHECK2.txt): both headers CHANGED, default=same and every pre-existing macro =same.
  - The new CSpecialEffectsDef macro is DIFF.
  - The new CSubDefClassBase macro reads `same[0](cpp-err)` alone, because that header `#error`s without FABLE_RETAIL_DEF_CLASS_BASE;
    its effect shows in the rows' grades.
- **Includers:** all 4,224 landed sources and tests that reach either header (transitively, 209 headers) preprocess the same with and
  without the overlay (INCLUDERS_PP.txt).
- **R41-1 census** (CENSUS_raw.txt): the 133 landed sources naming CSpecialEffectsDef, compiled with catalog flags.
  - Only HEAD 0x00454629 (replaced here) defines `??0CSpecialEffectsDef`.
  - None defines `??_GCSpecialEffectsDef`, the CSpecialEffectsDef Transfer or `??_7CSpecialEffectsDef`. No landed object becomes newly NEQ.
- **R52-1** (LINK_R52*.txt): one VC7.1 link of the three new objects with 21 HEAD objects, both orders: 0 LNK2005. The 21:
  - the tree owners 0x004533C5, 0x004518B7, 0x0045106F, 0x004518E1, 0x00451046, 0x004507A1;
  - 0x005CD2A6, 0x005CD2FE, 0x00453888, 0x0045C8D3;
  - 0x00A96E40, 0x00A90AE0, 0x0045C79E, 0x00A96DA0, 0x00ADD020, 0x00AD9F10;
  - the slot rows 0x0045C77F, 0x00454643, the Alloc 0x00456037, 0x0044C0C0 and 0x0042D9A0.
  - With 0x0044F620 added, the only LNK2005 is HEAD's own Option S pair 0x0044F620 / 0x0044C0C0 (`??0CSubDefClassBase`), with none of
    these objects (`_with_0044f620` files).
  - Every symbol the two emitter objects share is a COMDAT (the ctor and dtor are implicit), so they link beside each other.
- **Tracker** (`trkrun.sh sm sm`, TRACKER_trkrun.txt): exactly EXPECTED_MOVES.tsv (4 moves). Multi-target symbols: 22 before and after
  (distinct symbol → target pairs).
- **Witness** (gen/wit.sh, the F47-2 simulation copy, as DEF48): 1 of 1 table lines reproduced. The missing pairs are the slot / descriptive
  pairs above (WITNESS_*.txt).
- **land_check pre (stock):** screen OK, then stops at the missing DEF49 claim line (land_check_pre.txt). lcrest (the rest of pre, with
  REL=nf303) PASS (land_check_rest.txt).

## Tests
HEAD tests kept (standalone; PassPatterns `00454629_TEST PASS`, `CLandscapeBackgroundPatch_00454647_TEST PASS`, `0045c8c3_TEST PASS`;
F47-1), all PASS.

## Landing
Independent of the other runs. Pull T3 (T3_PULL.tsv), TABLE_CHANGES, relabel, header overlay (HEADERS/engine/CSubDefClassBase.h,
CSpecialEffectsDef.h), then land.
