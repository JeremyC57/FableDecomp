# Unit wh3f_f571_4 = F571-4 (WH3F, workflow wfh3; the current repo tree; tracker base = own sandbox base of that tree)

**Verdict: held for one ruling (RWH3F-2), every other gate passes.** land_check pre's screen flags HEAD's own landed text, the 16 spaced
bytes of the "Init World Init" literal in an NF415 comment, in orig/0041735a.cpp and head/payload.json. Both must equal HEAD for the
stale check. The new row drops the fragment. Exempt the HEAD copies, or strip the fragment from HEAD first (RULINGS_NEEDED.tsv).

One row, one unit. 0x0041735A `CMainGameComponent::InitWorld` keeps its self `?InitWorld@CMainGameComponent@@IAEXXZ` (Ego_r.pdb + FableWin.pdb)
and its code bytes. Its row-local models are replaced by engine headers:
- the CMainGameComponent pad view -> engine/CMainGameComponent.h;
- WorldCtx -> CWorldInit;
- WorldObj -> CWorld;
- CountedPtr -> boost::scoped_ptr<CWorld>;
- CCharString2 -> fable_string.h CCharString.

Two new add-only opt-ins carry what the row needs (HEADER_QUEUE F571-4):
- engine/CWorldInit.h FABLE_RETAIL_CWORLDINIT_INLINE_CTOR: an inline default ctor in place of the declaration.
- engine/CMainGameComponent.h FABLE_RETAIL_CMAINGAMECOMPONENT_EVENTPACKAGE_INIT_DECLS: the protected InitEventPackageLoading /
  InitEventPackageSaving declarations (NF571's hunk, unchanged).

## Why NF571's probes read DIFFER(189v190) (evidence/probe/DIAGNOSIS.md)
- The ctor's field set was never the cause. A rebuild of NF571's draft (a reproduction, not a probe) matches retail instruction for
  instruction through +0x84, including all CWorldInit stores.
- The one-byte delta is the progress text. The draft's argument temporary `CCharString("Init World Init")` is built after the float
  push and passed with `mov ecx,eax`. Retail builds the string first at [ebp-4] and passes `lea ecx,[ebp-4]`.
- The fix is a block-scoped named local (`{ CCharString text("Init World Init"); DisplayProgress(text, -1.0f, false, false); }`), the
  form HEAD's row already used.
- **Probe budget: 1 of 2 used.** Probe 1 (five-field ctor + block local + rewritten test) passed on the first grade.

## CWorldInit field set (RULINGS_NEEDED RWH3F-1, non-blocking)
- **Retail is indifferent.** 0x0041735A is Fable.exe's only CWorldInit construction: there is one caller of the CWorld ctor 0x004A67D0
  (objdump census). It overwrites Component and PlayerManager before any call, so their zero stores fold away. Retail keeps three zero
  stores (+4, +0xC, +0x10, in that order), and both the 3-field and the 5-field body produce them.
- **Ego_r.pdb has no `??0CWorldInit@@QAE@XZ`**, so the ctor is inlined in release. FableWin.pdb (debug) has it out of line at
  0x018A95A0 (FableWin only, one PDB set).
- **Ego_d gives the length.** The carved record CWorldInit::CWorldInit is in main_game_component.obj and is 63 bytes long. VC7.1 /Od
  lengths of the candidate bodies (evidence/ctor/):
  - 5 fields = 63; 4 fields = 54; 3 fields = 44;
  - an empty C3DVector ctor = 14, and Ego_d's is also 14.
- Ego_d is a later compiler (VS2010-era STL names), and its template shapes do not calibrate. Every miss has Ego_d shorter than VC7.1,
  which cannot lift a 3- or 4-field body to 63.
- Landed: all five fields, in declaration order, with mem-initialisers. This is the best evidence, not a proof. Either body passes
  every gate below with the same leaf bytes.

## Row (rows/0041735a.cpp v orig/0041735a.cpp)
- **Defines:** NF571's screened macro set (CMainGameComponent INIT_PASS30 / CTOR / EVENTPACKAGES, SCOPED_PTR, CWORLD,
  CWORLD_CTOR_PASS23, CCHARSTRING, CDEFINITIONMANAGER, CRESOURCELIST, CRESOURCE, DEF_CLASS_BASE, STLP_LIST) plus the two new
  opt-ins.
- **Includes:** fable_string.h, engine/CMainGameComponent.h, engine/CWorldInit.h, engine/CWorld.h and
  engine/CGameDefinitionManager.h.
- **Body:** `CWorldInit init;` fills Component, PlayerManager = PPlayerManager.get() and DefinitionManager = &Get(), then
  `PWorld.reset(new CWorld(init));`. The two flag-guarded event-package calls and the block-scoped CCharString progress call follow,
  then `PWorld->Init()` (slot 9).
- **Kept from HEAD:** `// Leaf:`, which is defined in the new object (objcmp: graded True); the g_flag1 / g_flag2 stand-in names
  (DEBT); and the GEventPackageFileName / DisplayProgress declarations.
- **Comments:** HEAD's two byte-value comment fragments (string and float bytes) are dropped. Their addresses stay.
- **Test:** rewritten as tests/0041735a_test.cpp (also rows/0041735a_test.cpp for mkpair). It is a standalone model that defines the
  new object's 13 undefined spellings and checks:
  - the CWorldInit the CWorld ctor receives (Component, PlayerManager, DefinitionManager set; ScavengeWorld and DisplayEngine zero);
  - the reset target, the event-package flags and the text with length -1 at progress -1.0f;
  - the text destroyed before slot 9.
  - Result: vland behav PASS on the new side; HEAD's own test PASS on the HEAD side.

## Header (HEADERS/, HEADERS_wh3f_f571_4.diff against the current repo copies; base cmp-equal to the repo at hand-back)
- **engine/CWorldInit.h:**
  - ` CWorldInit();` is wrapped in `#ifdef FABLE_RETAIL_CWORLDINIT_INLINE_CTOR` (a 5-line comment and the inline ctor) `#else` (the
    original declaration) `#endif`.
  - The one changed line is the pin: `FABLE_STATIC_ASSERT(sizeof(CWorldInit)==20);` -> `FABLE_STATIC_ASSERT_AT(15, ...)`. The typedef
    name stays fable_static_assert_15.
  - pin_asserts (evidence/pin_asserts.txt): 0 left to pin after this.
- **engine/CMainGameComponent.h:** 8 lines added after the INIT_PASS30 `#endif` (line 111), under
  `#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_EVENTPACKAGE_INIT_DECLS`: `protected:` and the two declarations. Its only static assert is
  already pinned (AT 343).
  - The `protected:` cannot change a later member's access: every following block opens with its own specifier, and the class body
    resumes with `protected:`.
- **Census:** both macros are new. A grep of rebuild/, tools/ and docs/ finds them only in NF571's hand-back and HEADER_QUEUE.tsv.
  This unit's row is their only definer.
- **No new header**, so the RHP37-3 census does not apply.

## Gates (evidence/)
- **vland** (vland/; repo vland.py --recheck-landed; mkpair payloads with the overlay on the new side only):
  - non-strict: HEAD RELOCATION_MATCH PASS, new RELOCATION_MATCH PASS;
  - strict: HEAD HEADER_POLICY (SHARED_HEADER_AVAILABLE CMainGameComponent / CGameDefinitionManager), new RELOCATION_MATCH PASS.
    The strict debt is gone.
- **Objects** (objcmp/; vland work objects, /O1 /Oy-):
  - graded symbol True; leaf raw-equal and masked-equal, 190 / 190;
  - .drectve EQUAL (objcmp/drectve.txt).
  - Undefined symbols: 4 stand-ins out (??0 / ??1CCharString2, Construct@WorldObj, DeleteData@CountedPtr) and 4 PDB spellings in
    (??0 / ??1CCharString, ??0CWorld@@QAE@ABVCWorldInit@@@Z, ?reset@?$scoped_ptr@VCWorld@@@boost@@QAEXPAVCWorld@@@Z).
  - Three pick-any copies are gained: `??0CWorldInit@@QAE@XZ`, `??C?$scoped_ptr@VCWorld@@@boost@@QBEPAVCWorld@@XZ` and
    `?get@?$scoped_ptr@VCPlayerManager@@@boost@@QBEPAVCPlayerManager@@XZ`.
  - Not a rename-only row, so every gate ran.
- **pk** (pk/; repo pk_all --leaf=?InitWorld@...): `# leaf` names the self, source_a=yes, on both sides.
  - HEAD has no copies. The three gained copies are NOADDR, leafref n, reach n, so they may land (R524-1) and no `--addrs` is needed.
- **Layout** (layout/spec.tsv, LAYMOVE.tsv; committed laymove.py r3, --new-inc = overlay): 11 / 11 SAME_OFFSET, all numeric.
  - CMainGameComponent f1c / f24 -> PPlayerManager 28 / PWorld 36.
  - WorldCtx -> CWorldInit: sizeof 20 = 20; comp / z4 / f1c / defmgr / z10 -> Component 0 / ScavengeWorld 4 / PlayerManager 8 /
    DefinitionManager 12 / DisplayEngine 16.
  - CountedPtr -> boost::scoped_ptr<CWorld>: sizeof 4 = 4, ptr 0.
  - CCharString2 -> CCharString: sizeof 4 = 4.
  - WorldObj has no spec line: it is a vptr-only view (no data members). The allocation it stood for is `new CWorld`:
    - sizeof(CWorld) is 0x198 (engine/CWorld.h FABLE_STATIC_ASSERT_AT(536 / 677));
    - the raw-equal leaf pushes 0x198;
    - slot 9 is CWorld::Init (+0x24) in the raw-equal leaf.
- **Definer link** (link/; expectation in link/EXPECT_link.txt, written before the run). Set: the HEAD objects of 004a67d0, 0099ebf0,
  0099eae0, 00416056, 004160cc, 0044c6b0 and 004193e8, plus 0041735a HEAD v new.
  - unit: duplicates 0 -> 0, added 0, as stated.
  - Control (+ a planted second copy of the new object): added exactly 1, `?InitWorld@CMainGameComponent@@IAEXXZ`, as stated.
  - Unresolved, unique mangled names (link/unresolved_mangled.txt): 26 -> 23 (-3), as stated. The four stand-ins go and the reset
    spelling comes in. link/unresolved_counts.txt is the first tally, which read each message's first word; it was recounted from
    the same logs with no relink.
  - No landed `// Leaf:` names a gained symbol (grep: 0).
- **Callee pairs** (callee/differential.txt; reloc_identity.check on the vland objects, data references included):
  - both sides 190 bytes, built_sha1 equal, the same 14 offsets;
  - differential: exactly +0x3D (004a67d0), +0x4C (004193e8), +0x90 (0099ebf0) and +0xAE (0099eae0) respelled; the other 10 are SAME.
  - Absolute: SELF_EQ for 0044c6b0, 00bfea1a, 004a67d0, 0099af00, 00416056, 004160cc, 0099ebf0, 009e9f40 and 0099eae0.
  - SELF_NE for 004193e8 (its landed self is the stand-in ?SetData@T@@...: NAME_FIXES follow-up).
  - The three data globals have no self: 013b8660 agree_pdb; 013b85f8 / 013b85f7 are unchanged stand-ins.
  - vftables: none on either side (the object defines no `??_7`).
  - witness501s grade_src compiles with the base /O2 /Oy and cannot take the row's /O1 /Oy-. Its run (DIFFER 205v190 on both sides,
    identical) is not used; callee_pairs.py (tools/) runs the same reloc_identity.check on the correctly-flagged vland objects.
- **name_gate** (ng/; --flags /O1 /Oy-): FAIL(13) -> FAIL(5).
  - Gone: the 3 RELOC_NAME, 4 LOCAL_CLASS, 2 row SHARED_HEADER_AVAILABLE, and the two CCharString2 split FAILs.
  - Left:
    - RELOC_NAME 004193e8 'CCountedPointer<CEditTransactionBase>::DeleteData': relabel.tsv fixes it at landing;
    - 4 SHARED_HEADER_AVAILABLE (test), because the standalone test models CMainGameComponent, CGameDefinitionManager, CWorld and
      CWorldInit to define the callee doubles. HEAD's test already had the first two. DEBT; the strict vland passes.
- **Table** (TABLE_CHANGES.tsv; apply_table_dry.txt): 8 lines are witnessed by 0041735a, and 4 reproduce (InitEventPackageLoading /
  Saving, g_flag1 / g_flag2). The other 4:
  - `??0CCharString2@@QAE@HH@Z` 0099ebf0 and `??1CCharString2@@QAE@XZ` 0099eae0: delete. Their new pairs are already tabled under
    other witnesses (NF517 duplicates).
  - `?Construct@WorldObj@...` 004a67d0: replace with `??0CWorld@@QAE@ABVCWorldInit@@@Z`.
  - `?DeleteData@CountedPtr@...` 004193e8: replace with `?reset@?$scoped_ptr@VCWorld@@@boost@@QAEXPAVCWorld@@@Z`.
  - apply_table --dry: delete 2, replace 2, misses 0, multi-target 21 -> 21 new []. HAND_TABLE_CHANGES.tsv: none ({} 21 -> 21).
- **Old-spelling census:** the four old spellings are bound only by 0x0041735A in the table, and nothing in self_symbols has them.
  - In rebuild/src, rebuild/tests and rebuild/include, CCharString2, WorldObj, WorldCtx and CountedPtr::DeleteData occur only in this
    row and its HEAD test, and both are replaced.
  - After the unit, no landed object emits them, so dropping the lines loses nothing.
- **Includers** (includers/, equiv/):
  - The hclosure of CMainGameComponent.h is 1,739 rows; that of CWorldInit.h is 9 rows (a subset; no header includes CWorldInit.h,
    and the 9 rows open it directly, mostly from tests).
  - **equiv real** (repo tree v overlay): 1 / 1,739 differ, 00839420. It is a path artefact: `__FILE__` in GFDebugPDynamicCast.h
    (not edited) expands to the tree path. Its VC7.1 objects are identical (below).
  - **Token tree** (a typedef planted after the guard of both edited headers): 638 rows flag (611 src, 93 test lines). The other
    1,101 rows never open either header: gcc cpp -H on every source and test, 2,202 / 2,202 read n / n (equiv/noflag_reach.tsv).
    Positive control: noflag_reach_control.tsv shows y for flagged rows.
  - **objeq**, HEAD v overlay (census_cc.py, catalog flags the same on both sides; includers/objeq_sample.txt): 13 / 13 SYMS_EQUAL
    SECTIONS_EQUAL. The sample:
    - the neighbouring opt-in definers first: 00417a58 (INITSOUND, the block right after the hunk), 00418dca (CTOR + EVENTPACKAGES),
      0041726d / 00416953 (EVENTPACKAGES), 0049d8e0 (EVENTDISPATCH + PEEK...), 0121b9b0 (EVENTDISPATCH), 0064a639
      (CWORLD_CTOR_PASS23);
    - the CWorldInit.h includers 004a1840 and 0064a639, src and test;
    - the equiv artefact 00839420;
    - two plain includers, 00402510 (/Gr /GS) and 00406a80.
- **Hash-keyed lists** (hashlists.txt): 0 lines for 0041735a, case-blind, in datum_witnesses, einit_anchors and einit_thunks.
- **T3** (t3/t3_grep.txt over the row and its relocation targets 004a67d0, 004193e8, 0099ebf0, 0099eae0, 00416056, 004160cc,
  0044c6b0, 0099af00, 009e9f40, 013b8660, 013b85f8, 013b85f7, 00bfea1a): 9 lines (00bfea1a: 0), all pull_and_restore (T3_PULL.tsv). None is closed.
  - 0x0041735A is in no column 2 / 3 (nf308 1087 names it in column 4).
- **Tracker** (tracker/; EXPECT.txt written first; trkdiff.txt; own sandbox base at HEAD, catalog relabel first). 4 addresses change:
  - 004a67d0: split_fixable n 2 -> agree_pdb n 1;
  - 004193e8: split_unknown n 2 -> split_fixable n 2. This is a narrowing: the stand-in DeleteData gives way to the FableWin PDB
    reset, and the catalog becomes boost::scoped_ptr<CWorld>::reset;
  - 0099ebf0: split_fixable n 11 -> 10;
  - 0099eae0: split_fixable n 55 -> 54.
  - agree_pdb 32,762 -> 32,763; split_unknown 6,194 -> 6,193; split_fixable 3,696 -> 3,696. **0 NEW_SPLIT**, exactly as EXPECT.txt
    stated. EXPECTED_MOVES.tsv holds the two status moves.
  - The own base differs from lwh2/post_trk at 29 addresses (the wfn1 landing). None of this unit's addresses is among them.
- **land_check pre** (land_check_pre_rundir.txt, re-run on the final run dir): the screen finds "spaced hex dump" in
  orig/0041735a.cpp and head/payload.json, and nothing else.
  - That text is HEAD's own landed source (its NF415 / NF239 byte comments). orig/ and the HEAD payload must equal it for the stale
    check.
  - The new row drops those byte fragments, so after landing the finding is gone. This is RULINGS_NEEDED RWH3F-2, and it is the hold.
  - The holds stage did not run, because pre stops at stage 1. By hand:
    - 0x0041735A is in no T3 column 2 / 3;
    - its lock is released at hand-back;
    - its only claim lines (NF571 pool) are `done`;
    - the `wfh3` claim is open (`claimed`), as for every wfh3 unit until the coordinator sets it to done.

## HOLDS / items this unit discharges
- NF571 VERDICTS.tsv: 0x0041735A held ("the port needs two header opt-ins (FOLLOWUPS F571-4) and then one byte of codegen"). This unit
  answers it.
- HEADER_QUEUE.tsv F571-4 (open): this unit answers it.
- No HOLDS*.tsv under rebuild/candidates/manual (pending hand-backs included) names 0x0041735A, 0x004193E8 or 0x004A67D0.
  0x004175E5, the "HOLD" in NF571's verdict, is a row in the coordinator's NF568 pool. This unit neither edits nor locks it, and the
  INIT_PASS30 branch it shares is defined only by this row.
- The nflocks of 004193e8 and 004a67d0 are free (no owner file), so relabel.tsv touches no locked row.

## Relabel / names
- relabel.tsv: `004193e8	boost::scoped_ptr<CWorld>	reset`.
  - The old catalog name came from labels_manifest_sync 2026-11-03 and bsim_port_audit (similarity 0.70) on Ego_r
    ?DeleteData@?$CCountedPointer@VCEditTransactionBase@@@@SIXPAX@Z. That is a static __fastcall with no stack argument.
  - The retail body is thiscall with one stack argument (ret 4): old = px; px = p; if (old) delete old. Its one caller is 0x0041735A,
    on CMainGameComponent+0x24 (PWorld, boost::scoped_ptr<CWorld> in struct_layouts_egor).
  - FableWin.pdb ?reset@?$scoped_ptr@VCWorld@@@boost@@QAEXPAVCWorld@@@Z (one PDB set).
- PDB sets of the spellings the row now binds:
  - `??0CWorld@@QAE@ABVCWorldInit@@@Z`: Ego_r + FableWin;
  - `?reset@?$scoped_ptr@VCWorld@@@boost@@...`: FableWin only;
  - `??0CCharString@@QAE@PBDJ@Z` / `??1CCharString@@QAE@XZ`: the landed PDB selfs;
  - InitEventPackageLoading / Saving: Ego_r + FableWin `..._NPB_W@Z`. Retail builds without a native wchar_t: `PBG`, the landed
    selfs.
  - None of these is in egod_carved_names.
- FOLLOWUPS.tsv (top level) WH3F-FU1: the 0x004193E8 self respell (a port of that row, not landed here). NAME_FIXES.tsv is header-only,
  so EXPECTED_MOVES (004193e8 -> split_fixable) holds.

## Locks / landing
- Lock 0041735a (WH3F) was taken with the marker absent and is released at hand-back (LOCKS.txt).
- DEBT.tsv: the 0x004193E8 SELF_NE, the g_flag stand-ins, and the test's SHARED_HEADER_AVAILABLE 2 -> 4.
- orig/ (source + test) is cmp-equal to the repo at hand-back, and so are both header bases.
- **Lands:**
  - rows/0041735a.cpp and tests/0041735a_test.cpp;
  - HEADERS_wh3f_f571_4.diff;
  - TABLE_CHANGES.tsv (2 delete, 2 replace);
  - relabel.tsv (004193e8);
  - T3: restore all 9 pulled lines.
