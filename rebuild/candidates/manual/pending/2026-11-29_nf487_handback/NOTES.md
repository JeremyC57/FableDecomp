# NF487 hand-back (2026-11-29): T1 call-site lines, round 4 (continuing NF485)

## Setup
- Tools copied from NF481 / NF485 with agentNF481 / agentNF485 -> agentNF487 and lock owner -> NF487.
- Symbol cache: NF481's 1,245 entries plus NF485's (1,536 in all) in work/symcache. Entries are keyed by source hash, so changed sources miss
  and get rebuilt.
- Sandboxes: work/rsroot (repo tools) and work/trk (tracker), each with symlinked sources and copied catalog / oracles.
- Baseline tracker at HEAD (work/trk_base.log): agree_pdb 31,186, T1 1,696.
- open485 over NF485's STATUS: all 56 researched and 159 residue-next lines are still open.

## Findings so far
- **Generator bug (gen487 = gen481 + fix).** For `@x@N` C fastcall stand-ins, the clang type `R (P) __attribute__((fastcall))` was parsed
  with a greedy `(.*)`, which swallowed `) __attribute__((fastcall` into the last parameter. Every one-object `@x@4` stand-in then failed the
  objarg test ("free stand-in for a member with arguments"). With the fix, 7 of NF485's R481-3 BOTH lines generate (d1).
- **The nine CInputProcess lines (-> 0x00A0D3D0 ~CAInputProcess) are stale table lines.** The 9 thin rows (0x0048B3B0 ...) include the
  0x00488D10 owner unit (NF424 S1 header port), and no landed source declares the witness spellings any more. They need table work, not
  generator work.
- **R481-11 body check (step 2a): it does not discriminate.**
  - The landed 0x0041A3D0 and 0x0041A3F0 both return L"Data\\Sound\\".
  - In each donor (Ego_r, FableWin), the bodies of both GetHDMusicDir and GetDVDMusicDir also return that same literal.
  - So no body evidence contradicts the respell, and none confirms it. Identity rests on RegisterMusic call order (retail and both donors)
    plus TU order (Ego_r directory_names.obj, FableWin).

## Batch d1 (gen487 parse fix: R481-3 BOTH lines + 3 residue-next lines): 10 gated, 7 ACCEPT, 3 HOLD
- **Rows:**
  - from the R481-3 BOTH lines: 00453e51 (destructor shape), 0057463b, 008902b0, 00892030, 00899cf0, 0089b330, 008b6530;
  - from residue-next: 0041735a, 006a73f0, 006a7400.
- **Generator fixes found on the way (gen487):**
  - the `@x@N` attribute parse;
  - a virtual P in the objarg shape is now called qualified (008b6530 DIFFERed 20 v 21 before the fix, and is ALL_EQ after).
- **Hand change:** 0041735a, arguments in PDB order (R485-3, as 006ac910). Its test links the row, so it carries a q2 test: the
  DisplayProgress stub is renamed to `NProgressDisplay::DisplayProgress` with the parameters in PDB order. The other 9 tests are standalone
  copies and are unchanged.
- **Regression control** (evidence/gen_regression_control.diff): gen481 and gen487 were run on NF485's locator output. Every gen481 PLAN line
  (18) and every row file reproduces byte-identically; gen487 only adds the 3 new lines.
- **Prechecks:** clang PASS on every HEAD row / test, the new rows and the q2 test (pre_d1*.log).
- **Gates:**
  - vland HEAD = new: 10 / 10 RELOCATION_MATCH PASS.
  - objgate: ALL_EQ 10 / 10.
  - name_gate: NO_WORSE 9, WORSE 1.
  - pk: BAD 0.
  - /FORCE link: duplicates 0 -> 0; 10 new unresolved names, all renames of HEAD-unresolved names; linkv PASS.
  - xrcheck: 10 renames, 0 bad. xr2: 0 BAD.
  - census: NONE 8. @DisplayProgress@16 had 111 candidates (cap 150), all compiled.
  - dtorsym481 (00453e51): no ??_G / ??_E / ??_7 added.
- **r449d strict:**
  - 0057463b (CTCInventoryExperience) and 00892030 (CMiniMapDisplay) go PASS -> HEADER_POLICY: held (d1_hold).
  - The other 8 rows are either HEADER_POLICY at HEAD already or PASS -> PASS (006a73f0, 006a7400).
- **Other hold:** 0089b330, name_gate WORSE (a new SHARED_HEADER_AVAILABLE FAIL for CTCHeroAttachableAppearanceModifiers).
- **TABLE_CHANGES:** 7 deletes plus 1 add (`??1CCombatAbilityBlockingData@@UAE@XZ` -> 00453e1a, the PDB spelling had no line). HAND: none.
- **0x00453E1A identity check** (the one destructor line d1 lands): the generator's identity guard matches only `C..._Destruct` stand-in
  names, so the `Member_dtor` stand-in passed it unchecked. Checked by hand:
  - the target row's identity is its own: its caller 0x004549B2 is slot 0 of vftable 0x01232DEC (RTTI .?AVCCombatAbilityBlockingData@@);
  - FableWin carries the name, Ego_r does not;
  - 00453e51 calls it on the member at +0x28, a member destructor rather than a base destructor (its base destructor is ~CResource);
  - no vftable of 00453e51's own class is involved.
  The name stands and the row is kept.
- **r3 debt (one T3 family line each):** bodiless CCombatAbilityBlockingData, CThingCreatureBase, CTCHeroExperience, CCombatActionBase (with
  `friend struct ::CCreatureAction_GetUpFromSitting`), NProgressDisplay, NCreatureMode.

## Batch d3 (new gen487 shapes over the step-1 lines): 14 gated, 4 ACCEPT, 10 HOLD
- **Shapes added to gen487** (each declines with a precise reason outside its conditions):
  - **M2F:** a thiscall stand-in member with no parameters becomes a P `__fastcall` free / static function. Either P takes the object as
    its one pointer / reference parameter (ecx = this either way), or P is a parameterless static and the call's object is `this`.
    Rows: 00587a41 (static Cancel, implicit this), 00688ba0, 00753c70, 0088e8d0. 006e0fa0 was generated but pulled: NF486 has that row.
  - **STD2FAST:** a `__stdcall` stand-in becomes a static `__fastcall` P, only when the VC7.1 rule (abicut485) puts every P parameter on the
    stack (class by value, float, double). Rows: the four AddGossip* callers 008a9db0 / 008a9dd0 / 008a9e30 / 008a9e60.
  - **NESTDTOR:** for R481-7 base-destructor lines only (whitelist work/r4817_base.txt), a nested PDB class gets an outer bodiless class:
    `class CTCCreatureModeManager { public: class CModeBase { public: virtual ~CModeBase(); }; };`. Rows: the six CMode* deleting
    destructors. CLevelLoader declines: its protected destructor needs a friend on an unproven self (NF281 D1).
  - **Precise declines** (R481-3 research lines): stdcall / cdecl / `@x@0` stand-ins for thiscall members ("no object expression at the call
    site"), parameter-count lines, and protected P with a friend on a stand-in.
- **Gates:**
  - vland HEAD = new: 14 / 14 RELOCATION_MATCH PASS.
  - objgate: ALL_EQ 14 / 14, including the nested destructor and the parameterless static with an implicit this.
  - name_gate: NO_WORSE 14. pk: BAD 0.
  - link: duplicates 1 -> 1; 9 new unresolved names, all renames of HEAD-unresolved names; linkv PASS.
  - xrcheck: 14 renames, 0 bad. xr2: 0 BAD.
  - census (the 4 kept rows): NONE 4.
  - dtorsym481 (NESTDTOR rows): no ??_G / ??_E / ??_7 added (evidence/dtorsym_nestdtor.txt).
- **r449d strict:** 10 rows go RELOCATION_MATCH PASS -> HEADER_POLICY and are held (d3_hold): all 6 NESTDTOR rows (CTCCreatureModeManager has
  engine/CTCCreatureModeManager.h) and all 4 STD2FAST rows (CTCAIScratchpad has a header). The bytes are proven; each family is a header port
  (one T3 line each). The 4 M2F rows are HEADER_POLICY at HEAD (3) or PASS -> PASS (1).
- **NESTDTOR pilot result:** the CMode* family is a header port. The six lines keep their proven name (R481-7); the route is the
  CTCCreatureModeManager header (its CModeBase already declares `virtual ~CModeBase();`), and it is not open to a bodiless model.
- **TABLE_CHANGES:** 4 deletes. HAND: none.
- **r3 debt:** NUISystem::CRedefinerList, NInputProcess, NCreatureMode (x2).

## Batch d2 (NAME_FIXES R481-11): 2 gated, 2 ACCEPT
- **0042ded5 GPlayMusic:** `GetDVDMusicDir` -> `GetHDMusicDir`, applied with `access_fix.py --rename-pairs`. It is one pair (work/d2_pairs.tsv), run
  from work/rsroot: ACCEPT, objsec ALL_EQ under the one rename, RELOCATION_MATCH PASS.
  - The row adds a `// Naming (NF487, R481-11)` comment with the evidence. The test is a standalone copy, but it carries the same
    identifier-only rename (q2), so the names agree.
  - Identity: call order plus TU order (NF485). The body check does not discriminate: all four bodies (landed and donor, both names)
    return the same literal.
- **006be080 RegisterMusic** (NF481 b6 hold): regenerated with gen487 from a fresh locator run. It is byte-identical to NF481's held row:
  `GetSoundDataDirectory` -> `NResourceDirectoryNames::GetDVDMusicDir`.
- **Prechecks:**
  - clang PASS on both rows and the q2 test;
  - the landed 006be080 test is TOOLCHAIN_ONLY and passes VC7.1 cl /Zs (zs_d2.log, with the broken-file control ZS_FAIL rc=2).
- **Gates:**
  - vland HEAD = new: 2 / 2 RELOCATION_MATCH PASS.
  - strict: HEADER_POLICY -> HEADER_POLICY (no flip).
  - objgate: ALL_EQ 2 / 2. name_gate: NO_WORSE 2. pk: BAD 0.
  - link: duplicates 0 -> 0, no new unresolved names, PASS.
  - xrcheck: 2 renames, 0 bad. xr2: 0 BAD.
- **Census and table (the trap the advisor named):**
  - GetSoundDataDirectory: NONE.
  - GetDVDMusicDir: REFS 0041a3f0. That hit is the definer of GetDVDMusicDir (its own self, target 0041a3f0), not a caller of 0041a3d0.
  - tablefix481 had written a rewitness of (GetDVDMusicDir, 0041a3d0) -> 0041a3f0. NF487 replaced it by hand with a delete of
    (GetDVDMusicDir, 0041a3d0, 0042ded5); the original is kept in evidence/HAND_TABLE_CHANGES_tablefix_original.tsv.
  - (GetHDMusicDir, 0041a3d0) keeps its line, witness 006be080.
  - TABLE_CHANGES, in order: delete GetDVDMusicDir / 0041a3d0 / 0042ded5 (moved here from HAND, so no file ever makes a multi-target
    symbol), delete GetSoundDataDirectory / 0041a3f0, add GetDVDMusicDir / 0041a3f0 / 006be080. HAND is header-only.
  - The tracker dry run must show GetDVDMusicDir binding one target only.

## Batch d4 (R485-2 pilot, 2 rows): 2 gated, 2 ACCEPT (conditional on R487-3)
- **Rows and shape:** 00f2a0f0 (3 lines) and 004336bc (4 lines). gen487 ADDR shape, enabled only for those two rows (env ADDR_ROWS):
  - a cdecl allocator stand-in whose address is stored becomes a bodiless `class Q { public: static R* __fastcall Alloc(void); };` (r3);
  - each use becomes `reinterpret_cast<row pointer type>(&Q::Alloc)`, for example `CDefClassBase * (__cdecl *)()`.
- **Condition check:** the PDB member is static (SI) with no parameters, so the parameter bytes are equal (0 = 0). The conventions differ by
  name, cdecl v fastcall, but emit the same code. The PDB's own `CDefClassInit::AllocFunc` is `__cdecl` (struct_layouts_egor), so retail's
  source needed the same cast. RULINGS_NEEDED R487-3 asks which reading of the condition applies.
- **Prechecks:** 00f2a0f0 clang PASS. 004336bc goes the NF305 Q2 route:
  - clang gives the same address-of-temporary error on HEAD and new;
  - with `-Wno-address-of-temporary` there are 0 errors on both (pre_d4_noaot.log);
  - VC7.1 cl /Zs is ZS_OK on HEAD and new, and the broken-file control gives ZS_FAIL rc=2 (zs_d4.log).
  Both tests are standalone copies and are unchanged.
- **Gates:**
  - vland HEAD = new: 2 / 2 RELOCATION_MATCH PASS.
  - strict: HEADER_POLICY -> HEADER_POLICY on both (no flip).
  - objgate: ALL_EQ 2 / 2. name_gate: NO_WORSE 2. pk: BAD 0.
  - link: duplicates 0 -> 0; 7 new unresolved names, all renames of HEAD-unresolved names; linkv PASS.
  - xrcheck: 7 renames, 0 bad. xr2: 0 BAD (the DIR32 to each Alloc target).
  - census: NONE 7.
- **TABLE_CHANGES:** 7 deletes plus 3 adds (`?Alloc@CScriptDef` / `CCutsceneDef` / `CRegionScriptDef`, which had no line).
- **r3 debt:** bodiless CScriptDef, CCutsceneDef, CRegionScriptDef, CEngineDef, CEngineVideoOptionsDef, CControlsDef,
  CConfigOptionsDefaultsDef.

## New-name census (work/newname_census.txt, copied into d1/evidence)
No address other than the target defines any of the 20 new names, by self_symbols.tsv: 0 conflicts.

## Step 3 / step 4: the 159 residue-next lines (TRIAGE.tsv, tools/triage487.py)
- **By class:** PORT 123, EXT 23, BATCH 10 (d1: 3, d4: 7), RESEARCH 2, HELD 1 (008c6b20, NF485's c1 hold).
- **PORT families** (each needs a header or class model; listed, not done):
  - template-function instances that llvm-undname cannot read (`??$...`: GFSerialiseMap*, CThingSearchTools::Get*, CCountedPointer
    converting constructors): 45;
  - stand-in declared by a header / implicit: 14;
  - generated, but precheck fails (nested PDB types CTCBase::CRegisteredTCInfo / CGraphicDataBank::ETextureType, a row symbol named like
    the PDB class, smart pointers for references, incomplete PDB classes, missing m_pGame): 14;
  - special members: 9;
  - parameter types: 8;
  - enums with no shared header: 8;
  - return types: 6;
  - inline models: 5;
  - templates: 4;
  - vftables: 4;
  - protected P: 2;
  - macros: 2;
  - nested: 1;
  - clang error: 1.
- **EXT families** (a tool can do these; ordered by size):
  - **non-call reference (12):** the largest, so built first. The ADDR shape covers the 7 R485-2 allocator lines (d4 pilot). The 5 left
    are member pointers / thread entries (CQ_AcolyteParentScript WatchFor*, MicrothreadEntry, IsLandscapeToBlockCameraBetween) and need
    their own shape.
  - overlapping edits: 6;
  - `_x@N` stdcall names not parsed: 5 (the same fix pattern as the `@x@N` bug);
  - callee text: 4;
  - no header comment block: 2;
  - shared line: 1.
  These are the next generator work.

## Step 1: what is left of the released lines (STATUS.tsv `residue`, 29)
- R481-3 lines the new shapes decline, with reasons:
  - stdcall / cdecl / `@x@0` stand-ins for thiscall members: no object expression at the call site;
  - parameter-count lines;
  - free fastcall stand-ins whose extra edx argument would change bytes;
  - protected P with a friend on a stand-in (NF281 D1).
- CLevelLoader (0x006C2E90): its protected ~CSuspendableProcessMicrothread needs a friend on the unproven self
  CLevelLoader_CompositeScalarDeletingDestructor.

## Tracker dry run (tools/trackdry481.sh d1 d2 d3 d4; evidence/trackdry_d1234.txt)
- apply_table: 0 misses in every file.
- Multi-target count: 1 -> 1. A first run had the d2 delete of (GetDVDMusicDir, 0041a3d0) in HAND_TABLE_CHANGES, which made TABLE_CHANGES
  alone go 1 -> 2 (the NF481 b6 condition). The delete now heads d2/TABLE_CHANGES.tsv and HAND is header-only. The rerun
  (evidence/trackdry_d1234.txt) shows no new multi-target symbol in any file.
- NF487's tables move 17 targets to agree_pdb: agree_pdb 31,186 -> 31,203, T1 1,696 -> 1,680, split_pdb_multi 44 -> 43 (GetDVDMusicDir).
- By batch:
  - d1: +5 (split_fixable -> agree_pdb);
  - d2: +2 (one split_fixable, one split_pdb_multi);
  - d3: +3;
  - d4: +7, conditional on R487-3.
  Each of these 17 targets is a target in that batch's TABLE_CHANGES.
- The rerun reads 31,204. The extra one is 0x0080D750 (CTCDExplosion::FrameUpdate, self now UAE): a HEAD change during the session
  (work/trk symlinks the live sources), not NF487's.
- Every batch's orig/rows and orig/tests still equal HEAD (checked at hand-back).

## T3 debt lines to book (one family line each)
- **Header ports from the strict check (holds):**
  - CTCCreatureModeManager::CModeBase destructor callers: the 6 CMode* rows, d3_hold;
  - CTCAIScratchpad::AddGossip* callers: 4 rows, d3_hold;
  - CTCInventoryExperience (0057463b) and CMiniMapDisplay (00892030): d1_hold;
  - CTCHeroAttachableAppearanceModifiers (0089b330, name_gate WORSE): d1_hold.
- **r3 bodiless declarations** (landed rows):
  - d1: CCombatAbilityBlockingData, CThingCreatureBase, CTCHeroExperience, CCombatActionBase, NProgressDisplay, NCreatureMode;
  - d3: NUISystem::CRedefinerList, NInputProcess, NCreatureMode;
  - d4: the 7 def classes.

## Hand-back
- **Ready:**
  - batches/d1: 7 ACCEPT;
  - batches/d2: 2 ACCEPT (land TABLE and HAND together);
  - batches/d3: 4 ACCEPT;
  - batches/d4: 2 ACCEPT (conditional on R487-3).
  Each is a land_scripted run dir with rows/, orig/, tests/ (d1: the 0041735a q2 test; d2: the 0042ded5 test), head/payload.json,
  RESULTS.tsv (no `; target`), SELF_SYMBOLS.tsv, UNITS.tsv, TABLE_CHANGES.tsv, HAND_TABLE_CHANGES.tsv and evidence/.
- **Holds** (locks released): d1_hold (3), d3_hold (10).
- **batches/t1_ruling:** 9 table-only deletes, conditional on R487-2.
- **Locks:** NF487 holds exactly the 15 ACCEPT rows (LOCKS.txt).
- **Overlap:**
  - no target or table line is shared between d1 / d2 / d3 / d4;
  - no row is NF486's (006e0fa0 was pulled for that);
  - no lock was taken over another owner's.
- No header changes, so no equiv_check is needed.

## Housekeeping
- No git, and nothing written under /home/user/FableDecomp.
- Repo tools ran from work/rsroot / work/trk, with symlinked sources and copied catalog / oracles; name_gate ran with S=work/fakeS (namegate438).
- clean.py was used for every removal (pull481).
- No processes were killed.
