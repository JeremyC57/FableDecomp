# HP9 (2026-11-29): does header health pay? Then full vftable slot lists, the CScriptThing ports, and the leftovers

## Item 1 measurement (gen_port, whole local-model pool, today's HEAD with HP8's 41 headers; evidence/GEN_PORT_POOL.tsv)
- Pool: HP6's 258 HEADER_NOT_INCLUDED rows (HP7's 252 GEN_PORT_ALL rows are these minus the 6 CScriptThing selves) plus HP7's 104
  add-only-declaration port rows (GEN_PORT_DECLS): 362 addresses.
- Generator verdicts on the 252 (HP7 baseline in brackets): OK 16 [38], already ported and landed (HEADER_ALREADY_INCLUDED) 45 [0],
  HEADER_ALONE_FAILS 21 [69], ROW_CLANG_FAIL 40 [22], FIELD_NO_EXACT_MAP 36 [30], STANDIN_OTHER_MEMBER_USED 23, K_LAYOUT 20,
  AMBIGUOUS_DECL 13 [11], COMPLEX_CONDITION 12, SIG_PTR_REF 6, PRAGMA_PACK 5, INCLASS_DEF 4, STANDIN_USED 3, STANDIN_NOT_FOUND 2,
  SIG_CV_OR_VIRTUAL 2, SIG_ARITY_USED_PARAM 2, DEF_NOT_PDB 1 [3], LOCK_HELD 1 (0x00B8FD90, HP8's, not mine).
- The 104 declaration rows (HP7's GEN_PORT_DECLS: rows whose non-virtual declaration gen_decls generates; the 77 virtuals were never
  in it) against the HEAD tree: 94 NOT_DECLARED + 10 HEADER_ALREADY_INCLUDED. That is not a header-health result: HP7 trimmed its
  declaration tree to 8 headers before landing. Re-measured with the declarations regenerated on a HEAD copy (work/inc_decl): below.
- Transition of HP7's 69 HEADER_ALONE_FAILS: 16 landed (HP8), 7 generator-OK (all HP8's own holds), 18 -> ROW_CLANG_FAIL,
  6 -> FIELD_NO_EXACT_MAP, 1 LOCK_HELD, 21 still fail alone. HP7's 38 OK: 29 landed, 9 still OK (all HP7 census holds).
- So on the 252: 45 landed + 16 generator-OK = 61 (24%), against HP7's 38 generator-OK (15%) and the pre-HP8 ceiling of about 30.
  Header health moved 23 of the 69 header-alone rows to landed or generator-OK, 24 to a later gate, and 21 (HP8's 19 plus the two
  held-out headers' rows) still fail alone.
- The 16 generator-OK rows are all rows HP7 or HP8 had already compiled and held (census / pk / STL chain / DIFFER / name conflict);
  they are routed by their known hold below, not regraded blind.
- **The 104 declaration rows, re-measured with the declarations in** (gen_decls.py regenerated on a HEAD copy, `work/inc_decl`,
  measurement only, not handed back; gen_port with HP7_HDR_ROOT = HP7_INC_NEW = that tree; evidence/GEN_PORT_DECLS_NOW.tsv): OK 1
  (0x00AC41D0, HP7's STL-chain hold), already landed 28 (10 of them HP7's decl_port), FIELD_NO_EXACT_MAP 25, HEADER_ALONE_FAILS 17,
  ROW_CLANG_FAIL 11, STANDIN_OTHER_MEMBER_USED 8, K_LAYOUT 4, SIG_CV_OR_VIRTUAL 3, STANDIN_USED 2, PRAGMA_PACK 2, other 3. Against HP7:
  only 2 rows moved (HEADER_ALONE_FAILS -> ROW_CLANG_FAIL). Header health gave this population nothing.
- **Verdict on "does header health pay":** it paid once (HP8: 16 landed + 7 generator-OK from 69 header-alone rows), but the
  generator-OK frontier is now exhausted: every OK row in the pool is a known hold. The next gates that block rows are ROW_CLANG_FAIL
  (40 + 11: mostly stand-in types in bodies and a missing CCharString / CWideString prerequisite include) and FIELD_NO_EXACT_MAP
  (36 + 25), not headers that fail alone (21 + 17). More header-alone fixes would move at most 38 rows to those gates.
- **Item 1 landing:** of the 16 + 1 generator-OK rows, **8 pass every gate** -> `UNITS/hp9_port` (one unit per row): 0x004DEC1C,
  0x004DDB66, 0x00AAF590, 0x0049D910, 0x00929E80, 0x00633400, 0x007E33A0, 0x009F8B10. Gates and holds: HEALTH.md, VERDICTS.tsv,
  HOLDS.tsv. So the whole pool has given 45 + 8 = 53 landed rows of 252 (21%); the generator ceiling is reached.

## Setup
- Sandbox: `work/inc_head` (copy of rebuild/include at start; sha1 of `find . -type f | sha1sum` = bf6fdd7c..., rechecked equal to the
  repo at hand-back), `work/inc_new` (edited), `work/inc_ctl` (planted control), `work/inc_decl` (measurement only). `work/root` and
  `work/root_head` symlink the repo with rebuild/include on the sandbox trees; their `work/` link points into my folder, not the repo.
- Tools: HP8's tools copied into tools/ with agentHP8 -> agentHP9 and the lock-owner screen HP8 -> HP9. New: `sigscan.py` (narrows the
  old-spelling census to rows that declare the exact old signature), `namers.py` (the RHP8-6 definer-link set), `callee_abs.py` (the
  absolute callee check), `vtcheck9.py` (item 2 fix), `port_cst9.py` (item 3), `rhp82.py` (the RHP8-2 control).
- Rules kept: no sleep, no git, nothing written in the repo, no rm, no `__asm` / `naked` / `_emit` (grep of HEADERS.diff `+` lines and
  of every unit row: 0). Every grade ran under `timeout 900`. Every compiled source passed a clang precheck in an earlier call
  (evidence/pre/), after its lock. Departure: the clang vtcheck and gen_port runs went beside tracker runs (python), never beside VC.

## Item 1 gates for UNITS/hp9_port (8 rows)
- vland HEAD and new, non-strict: MATCH / RELOCATION_MATCH PASS. Strict: 3 HEADER_POLICY -> MATCH, 2 MATCH -> MATCH, 3 HEADER_POLICY
  both sides (debt, RHP6-1; pk: those objects define no other function, so R502-2 has no NEQ copy).
- Leaf raw-equal; DEF delta exactly old self -> PDB self; UND delta empty except 0x009F8B10 (`__fltused`, the CRT float marker);
  no other body differs; `??_7` / `??_R` definers: none HEAD or new (vtbl gate).
- Callee: differential, relocation pairs equal HEAD v new for all 8 (`pairs_same`); absolute (evidence/CALLEE_ABSOLUTE.tsv):
  2 pairs, 1 at an open target, 1 not landed (0x004DDB66's `??$Transfer@J@CPersistContext` at 0x00431102).
- Old spelling (RHP6-2): the scoped census (evidence/CENSUS_SCOPED.tsv, SIGSCAN.tsv) narrows to the 38 rows that declare the exact old
  signature; all 38 compiled and graded at HEAD (evidence/CENSUS_COMPILED.tsv): none binds a target. Planted controls: the table
  witnesses 0x00AB2160 and 0x0074AF50 (graded in the same batch) flag their bindings at 0x00AAF590 / 0x0049D910.
- Definer link (RHP8-6): no other address claims any new self in self_symbols.tsv; the 16 landed rows naming a new self's member
  (evidence/NAMERS_ITEM1.tsv) compiled and linked with the unit objects: HEAD 5 duplicates -> new 4 (two `?Transfer@S@@` duplicates
  among 0x0045C8C3 / 0x004DDB66 / 0x004DEC1C go), 0 added by the 8; 0x005EE146 adds 1 (held). Planted copy of 0x00AAF590 adds 1.
- Table lines: the 8 rows witness no reloc_bindings.tsv line; their targets' lines (witnesses 0x0074AF50, 0x0121AF20, 0x00667D30,
  0x00418DCA, 0x00AB2160) already bind the new names. TABLE_CHANGES.tsv is empty and the dry run has no narrowed address.
- Hash-keyed lists: none of the 8 is in datum_witnesses.tsv, einit_anchors.tsv or einit_thunks.tsv. T3: no line names any of them.
- Tracker (evidence/tracker/hp9b.*, baseline and dry run back to back, REPO_STABLE): 5 split_fixable closed (4 agree_pdb, 0x00AAF590
  catalog_standin until CATALOG.tsv), 3 rtti_identified -> agree_pdb, **0 new splits, 0 narrowed**. (hp9a, with 0x0045C8C3, showed its
  new split; it is held.)
- The 8 row texts preprocess the same under the HP9 header tree (cppcmp, 8 SAME).

## Item 2: full vftable slot lists (evidence/VIRT77_HP9.tsv, VIRT_PILOT_RANK.tsv)
- **Slot-check fix (tools/vtcheck9.py):** the probe now reads only the class's primary vftable, and a header body with fewer slots than
  its retail direct base's primary vftable (ghidra_out/rtti_bases.tsv + rtti-vtables-full.tsv) is BODY_BASE_SHORT, never APPEND or
  OVERRIDE; APPEND also needs k >= the base count. Over HP8's 77: BODY_BASE_SHORT 69, NOT_IN_OWN_VFTABLE 4, OVERRIDE 1 (0x00B6CA20),
  NOT_NAMED_GAP 1, COMPLEX_CONDITION 1, PROBE_FAIL 1. HP8's two APPENDs were false: CGameScriptThing's default body has 1 slot against
  CScriptThing's 79 (its NSCRIPT body fails the probe), CSBGoal's has 1 against CSB's 5.
- **Pilot order:** none of the gap classes holds any of NF503's 371 virtual-letter rows, so the order is by gap holds: CGameScriptThing
  37, CCombatSequenceGeneric 7, CScriptGameResourceObjectScriptedThing 3, then 15 singles (RQ6).
- **Not done:** no `FABLE_RETAIL_<CLASS>_VIRTUALS` slot list was written (context went to items 1 and 3). The fixed check says the
  first blocker is the base headers' own slot lists (CScriptThing.h's default branch is flattened), so a pilot must start at the base.

## Item 3: CScriptThing (RHP8-5) -> UNITS/hp9_cst_killedby (7 rows, one unit)
- 0x00E04F10 and 0x00DBE4E0 ported onto engine/CScriptThing.h + engine/CCountedPointer.h (tools/port_cst9.py, HP7's 0x00D16570 form:
  ctor / dtor / MsgIsKilledBy / operator== defined inline after the include). RELOCATION_MATCH PASS HEAD and new, leaf raw-equal, strict
  HEADER_POLICY both sides (debt). pk with the selves' addresses: MsgIsKilledBy NEQ -> EQ at 0x004AAAF0; ??8 (operator==, 0x008AAE20)
  NEQ on both sides, not leaf-reached (debt); new CCountedPointer<CScriptThing> ??0 / ??1 / ??C pick-any copies NOADDR, each with the
  hash of landed copies (RHP7-3). `??_7CScriptThing@@6B@` defined HEAD and new by both (definer set unchanged); its UND list now names
  the 79 PDB slots instead of v001..v077.
- Census of the self's name: 125 landed rows name CScriptThing::MsgIsKilledBy; 120 compiled (3 fail clang outside toolchain headers:
  0x00D408B0, 0x00D9C2B0, 0x00E0D210; 2 are the ports). Their copies of `?MsgIsKilledBy@CScriptThing@@UBE...` hash two ways: 22 EQ-form
  (17 B) and 4 NEQ-form (20 B) in 0x00EDC980, 0x00EDCB80, 0x00E6AD20, 0x00E9DC80 (HP7's cst_wrap_t3 census rows). HP7's respells of those
  four (unchanged since HP7; HEAD sources equal HP7's orig/) were regraded: RELOCATION_MATCH PASS both sides, strict no worse, leaf
  raw-equal, both wrappers NEQ -> EQ, only DEF change the ??C pick-any copy (hash a037..., as landed copies).
- 0x004AAAF0 (HP7's pick-any self): MATCH HEAD and new, strict HEADER_POLICY -> MATCH, strict-leaf (LANDVERIFY_STRICT_LEAF=1) MATCH PASS.
- Unit gates: callee pairs equal HEAD v new for all 7 (evidence/CALLEE_ABSOLUTE_CST.tsv for the absolute list: operator delete and the
  unlanded CIsThingAlive only); definer link: the 7 unit objects + the other 116 compiled namers: HEAD 1 duplicate -> new 1,
  0 added; planted copy +1 (evidence/LINK_CST*.txt). No table line is witnessed by the 7; none is in the hash-keyed lists. Tracker
  (evidence/tracker/hp9c.*): 0x004AAAF0 rtti_identified -> agree_pdb, 0 new splits.
- T3: 0x00EDC980 / 0x00EDCB80 (nf291 lines 190, 191), 0x00E6AD20 (nf308 1166, nf326 2796), 0x00EDC980 / 0x00EDCB80 (nf326 2797, 2798),
  0x00E9DC80 (nf374 3200). Pull for the run and restore unchanged (RQ5).
- **Not done:** 0x00DA7830 (RQ4), so 0x004AAB30 and cst_wrap_t3's last rows (0x00F09950 + 0x004AAB30) stay held.

## Item 4
- **Headers still failing alone:** ranked in HEALTH.md / evidence/HAF_RANK.md; none fixed beyond the two below.
- **Overload choice in gen_port (0x009F2E50):** not done.
- **Census holds:** 0x004DEC1C and 0x00AAF590 land (item 1); 0x0045C8C3 holds on its stand-in callee (HOLDS.tsv).
- **CTCStealth.h / CTCTavernGameCardBase.h:** blocks gated on the configured prerequisite's own guard (RQ2). gen_port: 0x00747020 and
  0x008F09C0 OK; graded HEAD and new, non-strict and strict MATCH PASS; object gates PASS (evidence/GATES_ITEM4.tsv). **Owed before they
  land:** the definer link with their namers (0x006AB5D0; 0x007D5890 / 0x007D5FB0 / 0x007D6870) and the tracker dry run. The table binds
  a rival spelling at 0x00747020 (?GetMaxSneakingSpeed@CTCSneakMovement, witness 0x00664CB0), so 0x00747020 will read narrowed: that
  binder needs a NAME_FIXES-style respell; it is not a table line this pass can re-derive.
- **RHP8-2 control:** HEALTH.md; one block gains `&& !defined(FABLE_ENGINE_CARRAY_H)`.
- **R503-5:** engine/CParticleEmitter.h gains `FABLE_RETAIL_CPARTICLEEMITTER_NPARTICLEENGINE_SCOPE` (the default layout inside
  namespace NParticleEngine as `class`, plus `using NParticleEngine::CParticleEmitter;`). A clang probe mangles a parameter as
  `PAVCParticleEmitter@NParticleEngine@@` and keeps sizeof 0x16c. NF503's 6 rows were not regenerated or graded with it (owed).

## Headers (HEADERS/, HEADERS.diff): 4 files
C3DAnimFileSequenceChunk.h (1 gate line extended), CParticleEmitter.h (opt-in), CTCStealth.h and CTCTavernGameCardBase.h (top blocks).
equiv_check copy v copy over the 119-row includer closure: **0 differ**; a token planted at the end of all 4 headers flags 119 of 119
(evidence/equiv/). pin_asserts: 0 to pin (no unpinned assert moves). The only removed line is the extended `#if`.

## For the coordinator
1. Land HEADERS/ (4) with UNITS/hp9_port (8 rows) and UNITS/hp9_cst_killedby (7 rows; pull the 7 T3 lines, RQ5); apply CATALOG.tsv
   (0x00AAF590, 2 fields) before the tracker compare.
2. NAME_FIXES.tsv, DESCRIPTIVE.tsv, TABLE_CHANGES.tsv: empty. DEBT.tsv: 8 lines. HOLDS.tsv: 8 rows.
3. Locks held by HP9 (512, LOCKS.txt): the 17 handed over from HP8, the 9 HP7 holds, the 38 census rows, the 14 namer rows, the 123
   MsgIsKilledBy namers, 0x004AAAF0 / 0x004AAB30. Release on your word.
- `work/pay1`, `pay3`, `pay4`, `payc` hold oracle.tsv files (retail bytes): scratch, not part of the hand-back.

## Additions after review
- **Units land independently of HEADERS/:** both units were graded on the HEAD include tree, and their row texts preprocess SAME on the
  HP9 tree (cppcmp). A "no" on RQ2 / RQ7 costs no unit row; only 0x00747020 / 0x008F09C0 (not in a unit) need the HP9 headers.
- **hp9_cst_killedby namer coverage:** of the 125 namers, 0x00D408B0 and 0x00D9C2B0 failed clang and were not compiled; both only
  declare `virtual bool MsgIsKilledBy(const CCharString&) const;` with no body (grep), so they emit no copy. 0x00E0D210's HEAD object
  has no named copy (HP8 PK_ITEM4). The self's old spelling `?M@S@@QAEDH@Z` is HP7's census (CENSUS_COMPILED: no binder); no
  reloc_bindings.tsv line has target 0x004AAAF0. R502-2: the two strict-debt census rows' only NEQ copy (IsAlive, 0x004AB130) is NEQ at
  HEAD and not leaf-referenced (DEBT.tsv).
- **`??_7` / `??_R` definers (R487-1):** 0 of the 16 item-1 objects (HEAD and new) define one; the planted control (0x00E04F10's object,
  `??_7CScriptThing@@6B@`) flags (evidence/VTBL_DEFINERS.txt).
- **Catalog:** 0x007E33A0 and 0x009F8B10 carry another class's Module label; CATALOG.tsv gains their relabels (RHP6-7).
- **RHP8-2 control rerun on the HP9 tree** (evidence/RHP8_2_CONTROL_new.tsv): 44 of 44 (header, prerequisite) pairs stop, including
  C3DAnimFileSequenceChunk.h after CArray.h and the two new HP9 blocks after their prerequisites; 2 have no prerequisite.
- **Departures:** items ran out of order (item 3 and parts of item 4 before item 2's pilot, which was not written); 0x00B6CA20 (the one
  cleared override) was not generated; the clang vtcheck / gen_port runs went beside python tracker runs.
- **Locks (512, LOCKS.txt, owner HP9):** the 17 from HP8 (00747020 008f09c0 0045c8c3 004dec1c 00aaf590 005ee146 005ee24b 00669390
  00aaf800 00e0d210 00e04f10 00da7830 00d16d00 00d16920 00e2e520 00dbe4e0 00e503d0); HP7's held 0042d9d0 0049d910 004ddb66 00633400
  007e33a0 00929e80 009f1750 009f8b10; 004aaaf0 004aab30; and the census / namer rows compiled for the gates (full list in LOCKS.txt).
- **Old-spelling census widened (review):** the exact-signature narrowing (sigscan) was checked with a loose scan (any bodiless
  `M(...);` in a row naming K; evidence/SIGSCAN_LOOSE.tsv): 328 more candidate rows. 326 compiled (cl /c, catalog flags) and read for
  the exact old symbols (tools/undscan.py, evidence/CENSUS_UND.tsv): **none defines or references any of the 7 old self symbols**; a
  planted object referencing `?Hook@T@@QAEXHH@Z` flags. The 2 not compiled (0x00F08A30, 0x00F08C30, clang fails outside toolchain
  headers) name only their own nested `NScript::...::Init()` (T::Init's loose match), which cannot spell `?Init@T@@QAEPAU1@XZ`.
  With the 38 graded rows, every text candidate of the 8 rows' old spellings is covered.
