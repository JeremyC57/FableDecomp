# NF509 hand-back notes (2026-11-29)

**Status:** item 1 done (O1 + F2B, landing-ready); item 2 done (D8S: every gate passes, HOLD on ruling R509-3, the ctor row's own stand-in table); item 3 done (0 rows left: fewer than five, list
written); item 4 blocked on ruling R509-1 (the lsp.c side cannot go static as briefed), vorbisfile half not started (context budget, not blocked; F509-1).

| Batch | Rows | Verdict | Tracker dry run (same tree, catalog lines first) |
|---|---:|---|---|
| O1 | 1: 0x00B751F0 (owner body edit, self unchanged) | ACCEPT | no move (with F2B: see F2B) |
| F2B | 1: 0x00B7F3B0 (Option S thin row of 0x00B751F0; lands with / after O1) | ACCEPT | O1 + F2B: exactly 0x00B7F3B0 agree_unverified -> agree_descriptive (with the one-set DESCRIPTIVE line) / -> agree_pdb (without; R509-2), 0 new splits |
| D8S | 2: 0x009D5EE0 (owner, ??1 QAE -> UAE), 0x009D8140 (thin ??_G row) | HOLD 2 on R509-3 (every gate passes) | exactly 0x009D5EE0 agree_unverified -> agree_pdb (as stated before the run); 0x009D8140 stays agree_pdb; 0 new splits |


## Item 1: 0x00B7F3B0 (R506-1b)
- Step 1 (batch O1, owner 0x00B751F0): spelling 1 = define the landed opt-in `FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE` in the owner
  (as the sibling pass 0x00B761D0 does). pk_all `--leaf=?RenderIceForeground@CEngineWaterRenderer@@AAEXM@Z` (`# leaf` lines checked):
  HEAD resize 94 B NEQ (leaf-referenced) + erase 41 B NEQ; new resize 102 B EQ at 0x00B7EDF0, erase copy gone (now UND, bound to the
  landed 0x00B7C120 erase row), 0 NEQ. vland HEAD = new RELOCATION_MATCH PASS; leaf RAW_EQUAL. objsec: OTHER_DIFF = the resize COMDAT
  (94 -> 102) plus 11 dropped NOADDR STL helper COMDATs and erase DEF -> UND; `.drectve` equal. Strict (r449d) PASS both sides.
  Definer link (owner + 0x00B7C120 erase + 0x00B7EDF0 resize; plant stated first: +1 RenderIceForeground): HEAD 0 -> new 0, plant 1;
  the new UND erase resolves to 0x00B7C120's object, whose Leaf is exactly that UCPreTransposedBoneMatrix spelling (vland MATCH).
  Table lines witnessed by 0x00B751F0 (5: DisablePointLights, the three GetIce*VertexShader, SetupShadowFuncRenderStates) are leaf
  relocations, unchanged (leaf RAW_EQUAL): all reproduce (rgate507: table 5 REPRODUCED; callee differential + absolute PASS,
  42 pairs; ??_7 / ??_G definers PASS, control FLAGS). No hash-keyed list names 0x00B751F0. Tracker: no move (self unchanged).
  **O1: ACCEPT, 1 row, landing-ready.** (One spelling; the stop rule was not reached.)
- Step 2 (batch F2B, lands with / after O1): 0x00B7F3B0 as an Option S thin row of 0x00B751F0 (NF506's F2 form, thin506; the landed
  0x00B7EEC0 is the same form). The thin row compiles the O1 owner through FABLE_HDR_OVERLAY=work/ovlO1/include (tools/chainF2_509.sh);
  proof the overlay took: the thin object equals the NEW owner object section for section (THIN_V_OWNER: OTHER_SAME, symdelta 0) and
  differs from HEAD's owner (OTHER_DIFF n=12). Gates: vland HEAD = new RELOCATION_MATCH PASS; strict-leaf vland (LANDVERIFY_STRICT_LEAF=1)
  PASS at the AAE Leaf; strict HEAD HEADER_POLICY (row-local stand-ins) -> new PASS; LEAF_RAW_EQUAL; name_gate NO_WORSE (16 -> 6; the unit owner's own name_gate, R500-3: 0x00B751F0 HEAD 2 -> O1 2, NO_WORSE); pk_all
  `--leaf=?SetupIceForegroundShaderConstantsAndFog@CEngineWaterRenderer@@AAEXXZ` (`# leaf` checked) 0 NEQ, resize EQ 102 B (R506-1b
  answered); rgate callee differential + absolute PASS (16 pairs; definers FAIL/control FLAGS is the owner TU's own emission read through
  the thin row, as NF506 F2); census old QAE / new AAE: NONE (the header only declares the member: RHP14-5 text namers = the unit);
  s_unit_check (repo tool + overlay, --objdir): 241 -> 242 units, 0 failed, the new unit OK (DEF ok); definer link HEAD 0 -> new 0, plant
  +1 as stated; no table line witnessed by 0x00B7F3B0; no T3 line. Tracker dry run (O1 + F2B on one tree, catalog lines first): exactly
  0x00B7F3B0 agree_unverified -> agree_descriptive, 0 new splits; rerun without the line (compare OFnd): exactly 0x00B7F3B0 ->
  agree_pdb, 0 new splits (the AAE spelling is FableWin
  only, Ego_r / Ego_d silent, so the one-set rule owes a `one-source:fablewin-pdb` line; the landed twin 0x00B7EEC0 has none: coordinator).
  **F2B: ACCEPT, 1 row, landing-ready after O1.** HOLDS.tsv's 0x00B7F3B0 line (R506-1b) closes.


## Item 2: the CLoadingMemoryFailureHandler destructor unit (batch D8S; details LETTERS.md)
- Option S unit owned by the dtor row 0x009D5EE0 (self QAE -> `??1CLoadingMemoryFailureHandler@@UAE@XZ`, both PDB sets), the `??_G` row
  0x009D8140 its thin row (self unchanged), NF508's slot-1 completion kept (R508-3; 0x009D5F10's landed Leaf is the slot's name and the row
  is in the link set). HEAD's 3 definer-link duplicates, named before the run on today's tree: `??1CResource@@UAE@XZ`,
  `??1CResourceList@@UAE@XZ` (009fc690 / 009fc700) and `??1CEngineSurfaceCompositionManager@@UAE@XZ` (00b2d1b0 / 00b2f5d0); the unit
  link has exactly those 3 (0 over HEAD), the planted owner copy 4 (+1, as stated).
- Every gate in LETTERS.md passes, including the R508-2 sound census (177 rows, stated first; no outside binder or definer of the
  old / new ??1 or the ??_G). One question (R509-3): the ctor row 0x009D5EB0 still emits its own 1-slot stand-in table (HEAD debt,
  unchanged; proposed: land, port the ctor next, F509-4).

## Item 3: held letters deriving from CTCPhysicsBase -- fewer than five: list written, left
- Held letter rows in LETTERS.md / RESULTS.tsv of NF505-NF508 whose class derives from CTCPhysicsBase (ghidra_out/rtti_bases.tsv: the
  descendants are CTCPhysicsControlled, CTCPhysicsLight, CTCPhysicsNavigator, CTCPhysicsRigidBody, CTCPhysicsStandard): exactly the
  four NF506 V3_hold rows (F506-2): 0x007232E0 / 0x00723320 / 0x00723360 (CTCPhysicsLight) and 0x00724F80 (CTCPhysicsControlled).
- All four are already landed at HEAD by HP14 (each HEAD row defines FABLE_RETAIL_CTCPHYSICSBASE_VIRTUALS and carries the UAE Leaf).
  The other held letters (NF505 V1_hold CTCContainerRewardHero / CTCCameraPointShapeActivationBase / CTCHeroSpecialMovement; CTCNoise,
  CTCTrapBase; CModeStrafe / CStringAndCageBase; the DT classes) do not derive from CTCPhysicsBase. Remaining: 0 (< 5): nothing generated.
- Cross-check: the 68 addresses named in the four LETTERS.md files, looked up in the tracker rec dump: 0 have a self in a
  CTCPhysicsBase-derived class; DEBT_BY_CLASS.tsv's CTCPhysics lines are 0x004D297B (R499-4 cast debt), the four HP14 rows (RHP14-2
  flat-view debt) and 0x00724010 (callee stand-in): none is a held letter.
- For the record (not letters, not in scope): OPEN.tsv still lists CTCPhysicsBase / -Standard / -Navigator members as split_fixable
  T1 (0x006AF630 GetWorldMap, 0x006B0780 OnCreate, 0x006B0C10 SetPosition) and T3 (standin_alias / signature); F506-2 can close.

## Item 4: the vorbis_ftoi unit -- BLOCKED on the lsp.c side (ruling R509-1); vorbisfile half not started
- Storage class read (F507-2): `_vorbis_ftoi@8` is external in all four definers; os.h's MSVC branch decides `static` (brief).
- Blocker: 0x00CA3B10 (lsp.c's out-of-line copy) is a standalone row with NO caller in its own TU, and three landed lookup rows bind the
  EXTERNAL `_vorbis_ftoi@8` from their own TUs: 0x00CA3E50 vorbis_coslook (the reloc_bindings witness of `_vorbis_ftoi@8` -> 0x00CA3B10),
  0x00CA3EA0 vorbis_invsqlook, 0x00CA3F00 vorbis_fromdBlook. Made static, 0x00CA3B10's row is expected to emit nothing and the three callers
  to go resolved -> unresolved (expected, not compiled). 0x00CA4570's lsp.c TU (which already carries the lookup.c bodies) defines its own copy as a different text
  (`(int)f` under /QIfist, `__declspec(noinline)`), not the VORBIS_FTOI macro, so it is not a drop-in owner for 0x00CA3B10 either (expected to need byte work; not pk'd).
- Routes (R509-1): (b) leave the lsp side external (one external name, one address 0x00CA3B10) and make only the vorbisfile TU's copy
  static (0x00C8BB20 ov_read, 0x00C8BEE0 ov_read_float -- whose text has six `vorbis_ftoi(` lines including the definition; whether it calls it is to be read)
  with 0x00C89BE0 as F3's thin row, plus the admitted-list tracker rule for the static at 0x00C89BE0 and the s_unit_check `extern "C" { }`
  read fix; (a) an lsp.c Option S unit owned by 0x00CA4570 with 0x00CA3B10 and the three lookup rows as thin rows (byte work first:
  0x00CA4570's copy must be pk EQ at 0x00CA3B10). The `_FtoL@8` line of descriptive_names.tsv (0x00C89BE0) is replaced, not doubled.

## For the coordinator
- Landing order: O1 (0x00B751F0 owner body edit) first, then F2B (0x00B7F3B0 thin row; it compiles O1's owner). D8S is independent.
- HOLDS.tsv (2026-11-29_research): close the 0x00B7F3B0 line (R506-1b answered by O1 + F2B) and the 0x009D5EE0 line (NF507 DT_hold /
  F508-3, answered by D8S); the 0x00C89BE0 line's route becomes R509-1 (item 4).
- lint499: O1 and D8S OK; F2B's only FAIL is "self unit is 00b751f0" (R507-1: not a gate; the thin row's unit is its owner, as the
  landed 0x00B7EEC0). s_unit_check evidence files are trimmed to the unit line and the summary (the full listing trips lint's hex-run rule).
- The batch linkgate / linkv of D8S read 0 -> 1 because they link the owner and its thin row (one TU) together; the definer link (one
  object per TU) is the gate. F2B / D8S thin rows need the owner overlay to compile against the batch owner (FABLE_HDR_OVERLAY, see
  tools/chainF2_509.sh / chainD8S_509.sh); at landing the owner edit is in the tree and no overlay is needed.
- No oracle.tsv (retail bytes) in batches/, evidence/ or tracker/.
- Departures (RHP4-7): census / link-set compiles (unchanged HEAD rows, no lock) had no separate precheck (as NF504-NF508);
  rgate507 on O1 (object reads, no compile) ran during the census compile; the D8S layout check is lay509 (a direct clang record-layout dump), because layout505 cannot dump this row (as for
  NF508's D8_hold); tracker dry runs and s_unit_check / objdump reads ran only while no compile was running, except one s_unit_check
  (objdump only) and lint499 / origcheck (file reads) during the R508-2 census compile.

## Coordinator message (headers at 6e175a3cd2: CPlayerGui.h HP13_DECLS + three NPlayerGui_CDraw* HP15_DECLS blocks)
- None of my batch rows (O1, F2B, D8S), link-set rows or HP15's announced rows overlap. 12 rows of D8S's R508-2 census list reach the
  changed headers through rebuild/include (00491ad2, 00492381, 0064619f, 00646762, 00646f67, 00647ab4, 0064bfba, 006507d5, 006509f8,
  00650c1d, 00650e98, 006e5a00); the coordinator's equiv finds only 0x00437860 / 0x00437880 preprocessing differently (neither is mine),
  so their census objects are unaffected. Their work/symcache507 entries are keyed on the old header text: stale, re-key on next use.
  The census check's changed_after_stamp count includes those four headers.
- Tree movement during the run (files newer than my first precheck): the four headers above, HP15's landed rows (0x006EC4F0,
  0x008D29C0, 0x0046C6F0, 0x00461D50, 0x007232E0, 0x007E00D0, 0x0044C72B, 0x00437A00 / 0x00437A10 / 0x00437D00 / 0x00437660 / 0x004379B0)
  and the catalog. None of these rows is in any of my batch, link-set or census lists; none of the 12 header-closure census rows is in
  the D8S link set; my rows' catalog blocks are unchanged (no CompilerFlags) and origcheck reads 0 stale in O1 / F2B / D8S after the change.
