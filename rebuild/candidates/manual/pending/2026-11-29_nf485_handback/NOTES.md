# NF485 hand-back (2026-11-29): T1 call-site lines, round 3 (continuing NF481)

## Step 1: what is still open (fresh tracker, sandbox work/trk)
- Tracker at HEAD: agree_pdb 31,131, T1 1,704 (work/trk_base.log; work/trk_base_rec.json).
- tools/open485.py over NF481's 176 `residue-next` lines: all 176 are still open, split_fixable T1, and the pdb_spelling has not
  changed since NF481 classified them (work/open_rn.tsv).

## Step 2: generator rerun at HEAD (work/gen15)
- Locator: tools/ast485.py (ast481 plus `-Wno-address-of-temporary`; clang-only "deleted function cannot override" errors are set aside)
  over the 147 caller rows of those lines plus the two q2 rows (149 rows; one row, 0051c110, still has a real clang error).
- gen481 (gen14) unchanged: 27 PLAN lines in 23 rows; the rest is residue (gen15/RESIDUE.tsv). Families left (all lines of those rows):
  not demangled 44, special member / operator 24, stand-in declaration not in the row file 14, non-call reference 12, template function
  instance 11, stand-in declaration shares its line 7, vftable 6, overlapping edits 6, enum NEntityEvents 6, inline model 5, spelling not
  parsed 5, no reference located 4, callee text 4, and smaller (types, return / parameter types).
- Precheck of the 23 generated rows (work/pre15.log): 6 PASS, 3 fail only on the HEAD's own address-of-temporary error (NF305 Q2 route,
  below), 1 fixed by hand (00934920: `const_cast<CThing*>(reinterpret_cast<const CThing*>(...))` for a const PDB result), 13 still fail
  (nested PDB types `CTCBase::CRegisteredTCInfo` / `CGraphicDataBank::ETextureType` / `CTCCreatureModeManager::CModeBase`, a row symbol
  of another kind named like the PDB class (CAFile, CTCCreatureModeManager), a smart pointer passed for a reference, incomplete PDB
  class types (CThingManager, CDisplayManager), a missing member (m_pGame), an overload mismatch): residue-next.
## Batch c1 (gen15 output + the two q2 tests): 10 rows gated, 8 ACCEPT, 2 HOLD

### Rows and hand changes
- Rows from gen15: 006ac910, 007e5230, 008c6b20, 00eed6b0, 007ed170, 007fbe50, 0095b280, 00595582, 006c9350, 00934920.
- q2 tests (input/q2, diffed against HEAD: they change only the stub / test model):
  - `tests/00595582_test.cpp` and `tests/006c9350_test.cpp`, both in c1.
- Hand changes after gen15:
  - **00934920:** `const_cast<CThing*>(reinterpret_cast<const CThing*>(...))` for the const PDB result. The generator's single
    reinterpret_cast cast away const.
  - **006ac910 (R485-3):** arguments passed in the PDB order (`-1.0f, false, false`). The generator's positional casts DIFFERed
    (266 v 273).
  - **008c6b20:** the SetValue -> SetLifeTimeSeconds(float) line was dropped. The `(float)` conversion DIFFERed (442 v 439), so the line
    stays residue and the row would be done-partial.

### Prechecks
- clang, every row and test, HEAD and new: work/pre_c1.log, pre_c1b.log, pre_c1_tests.log.
- **NF305 Q2 route** for 007ed170, 007fbe50 and 0095b280, where clang fails only on the HEAD's own address-of-temporary error:
  - the same error fires on HEAD (pre_c1.log);
  - with `-Wno-address-of-temporary` both sides PASS (pre15_noaot.log);
  - VC7.1 `cl /Zs` is ZS_OK on HEAD and new (zs_c1.log).
- **D1 / NF300 D1 `cl /Zs`** for the tests that fail clang only on MSVC syntax: 006ac910, 00eed6b0, 006c9350 (landed) and the
  006c9350 q2 test (zs_c1.log).
- The `cl /Zs` control: a broken file gives ZS_FAIL rc=2 (zs_c2.log).

### Gates (evidence/ and work/)
- vland under one path, HEAD = new: 10 / 10 RELOCATION_MATCH PASS.
- **r449d strict** (`LANDVERIFY_STRICT_HEADERS=1`, HEAD v new, work/strict_c1{h,n}.log): every row is already HEADER_POLICY at HEAD,
  so there is no PASS -> HEADER_POLICY flip. The new SHARED_HEADER_AVAILABLE warns (CTCAIScratchpad, CTCInventoryItem, CTCDExplosion x2,
  CTCCreatureGroup, CThingCreatureBase) are the r3 debt lines.
- objgate ALL_EQ 10 / 10 with `.drectve` equal; name_gate NO_WORSE 10 / 10; pk BAD 0.
- /FORCE link:
  - duplicates 0 -> 0;
  - 3 new unresolved names, all renames of HEAD-unresolved data names (the BettingActive / BettingAmount / m_pInstance data targets
    have no row). linkv481 gives PASS.
- xrcheck: 12 renames, 0 bad; xr2 0 BAD.
- Census (ref_scan, scope tokens, symbol cache):
  - 9 NONE, 1 REFS (OnUseFailed: 007ed870 and 007ed560 still bind it, so the line is rewitnessed in HAND);
  - 2 NOT_COMPILED (SetPredicate, 396 candidates, and TransferIn, 243). NF485 stopped its own census vland after 249 of 599 objects.
    The 350 left were the slow quest-script candidates of those two symbols only, and would have passed the 3600 s timeout. Every other
    symbol's candidates had been compiled (work/actions.log).

### Holds (c1_hold; locks released)
- **008c6b20:** census NONE, but candidate 0077cd50 is locked by NF484, so the delete cannot be proved.
- **00eed6b0:** census NOT_COMPILED. SetPredicate has 396 quest-script candidates and needs a long census run on its own.
- **006c9350 (folded back to ACCEPT):** a census of TransferIn alone (`--cap 300`, work/rs_ti) had only 34 objects to compile, the
  other 209 being cached. Result REFS 00756d00, so the line is rewitnessed in HAND. The REFS line was patched into rs_c1/REFS.tsv
  (the earlier file is REFS_before_ti.tsv), then finalize481 --fold-only, tablefix, finalize and tablefix were rerun. The q2 test is back
  in c1/tests.

### Table and results
- TABLE_CHANGES: 7 deletes; HAND_TABLE_CHANGES: 2 rewitness (OnUseFailed -> 007ed870, TransferIn -> 00756d00).
- RESULTS reasons carry no `; target` (no binder rows).
## Batch c2 (hand respells of the "stand-in declaration shares its line" / "no header comment block" families): 7 gated, 6 ACCEPT, 1 HOLD

### Rows (work/hand16, `// Naming (NF485 hand):` lines)
- 00799120, 0083f640, 00bdc4f0: a one-argument `__fastcall` stand-in, which is thiscall-identical. Each becomes
  `reinterpret_cast<Q*>(p)->M()` on a bodiless PDB class (r3).
- 00746eb0: a free stand-in -> `NCreatureMode::IsCarryingTooHeavyWeapon(CThing const&)`, with the pointer passed by reference.
- 0078954d (`NThingMap::MaxLayers`) and 008f7bd0 (`NGlobalConsole::CombatParticleEffects`, declared before the row's made-up
  namespace): data, the same scalar type (R481-1 scalar: no cast).
- 0057462c: `CTCInventoryExperience::ProcessExperienceAction`.

### Pulled before gating
- 0079c640 and 007c3e90 (RemoveTC with the shared `engine/ETCInterfaceType.h`). The census of their old names is TOO_MANY: the scope
  tokens `That` / `Sub` give 533 / 336 candidates. They are prechecked (work/hand16) but not gated; their locks are released.

### Prechecks
- clang PASS on every row (HEAD and new) and on 5 of 7 tests.
- `cl /Zs` ZS_OK on the 0078954d test (old for-scope) and the 008f7bd0 test (`_assert`) (work/zs_c2.log, with the broken-file control).

### Gates
- vland HEAD = new: 7 / 7 RELOCATION_MATCH PASS.
- **r449d strict check:**
  - six rows are HEADER_POLICY at HEAD already;
  - **0057462c goes PASS -> HEADER_POLICY** (bodiless CTCInventoryExperience, which has a header). It is HELD (batches/PULLED.tsv ->
    c2_hold).
- objgate ALL_EQ 7 / 7. That includes 00799120, whose stand-in call is in tail position: both forms compile to the same bytes here.
- name_gate NO_WORSE 7 / 7; pk BAD 0.
- /FORCE link:
  - duplicates 1 -> 1 (one at HEAD already);
  - 2 new unresolved names, both renames of HEAD-unresolved data names (013ba848 and 013756f5 have no row). linkv481 gives PASS.
- xrcheck 7 renames, 0 bad; xr2 0 BAD.
- Census: 6 NONE, 1 REFS (g_NoMapwhoLevels is still bound by 0078971d, so its line is rewitnessed).
- TABLE_CHANGES: 5 deletes, 1 add (`?OpenShoppingInterface@CTCShop@@QAEXXZ` -> 00773b20); HAND: 1 rewitness.

### New-name census (evidence/newname_census.txt)
- No landed source defines any of the new names with another body.
- No landed source defines the four data names without `extern`.
## Step 3: research by script, no edits (RESEARCH.tsv; evidence/abicut485.tsv, dtorid485.tsv, dtor_multi485.tsv)

### R481-3: calling convention / parameter count (55 lines; tools/abicut485.py)
- abicut481 plus `@x@N` C names, by-value class sizes, and the VC7.1 __fastcall rule: only integral / pointer arguments go in ecx / edx,
  so a class by value or a float goes on the stack. The rule matters: counting `CCharString` by value as a register argument had made the
  four `AddGossip*` lines look WITNESS_ONLY.
- It also adds a register check: whether the callee reads ecx / edx before writing them.
- Result: BOTH 41, P_FITS 8, P_FITS_REG 4 (both cleanups fit, but the callee reads ecx, so it cannot be the __stdcall witness), UNKNOWN 2
  (a `PBox` by value with no layout; a tail with no `ret` in the catalog), **WITNESS_ONLY 0**.
- No ABI evidence against any target's proven name (BOTH = the cleanup cannot discriminate; never a confirmation). The lines are stand-in shapes (free __fastcall for thiscall, __stdcall for
  __fastcall static with only stack arguments, parameter-count stand-ins), and each wants a per-row respell, not a table edit.

### R481-7: destructor identity (9 suspects + the 9 CInputProcess lines; tools/dtorid485.py)
- **CMode* (6) and CLevelLoader:** P stands; these are base-destructor calls. Each caller is the derived class's scalar deleting
  destructor, the PDB class is its RTTI base, and the target stores that base's vftable. The CInputProcess family (9 callers -> ~CAInputProcess) is the
  same.
- **CBossDef / CHeroMorphDef: mislabel.** 0x004E0D7E and 0x004E424B both carry `??1CPatchTesselationEdgeStrip@@UAE@XZ`, so two
  different bodies have one name. Each is called by CBossDef's / CHeroMorphDef's own scalar deleting destructor. Each stores the
  CDefPointeeBase vftable, which is an RTTI base of the def classes and not of CPatchTesselationEdgeStrip. Both PDB name sets carry
  `??1CBossDef@@UAE@XZ` / `??1CHeroMorphDef@@UAE@XZ`, and Ego_r puts each in tc_register.obj with the class's `??_E`.
- The real ~CPatchTesselationEdgeStrip is 0x00BFC410: it stores the CPatchTesselationEdgeStrip vftable and is called from its `??_G`
  (vftable slot 0).
- NAME_FIXES.tsv lists both self fixes. The tracker sweep finds that `??1CPatchTesselationEdgeStrip` is the only T1 destructor spelling on
  more than one target (evidence/dtor_multi485.tsv).

### R481-11: GetDVDMusicDir
- **Call order.** Retail RegisterMusic (0x006BE080) calls 0x0041A3F0 and then 0x0041A3D0. Ego_r and FableWin RegisterMusic both call
  GetDVDMusicDir and then GetHDMusicDir, so 3F0 = DVD and 3D0 = HD.
- **TU order.** Ego_r directory_names.obj lists HD before DVD, and so do the FableWin addresses. That matches retail 3D0 < 3F0, and the
  four neighbours agree by tracker name.
- Retail GPlayMusic (0x0042DED5) calls only 3D0, which is HD. The landed caller's `GetDVDMusicDir` is wrong.
  - NAME_FIXES gives it a respell to GetHDMusicDir.
  - After that, 0x006BE080 (NF481 b6, pulled) can land with no multi-target symbol.
  - The donor GPlayMusic cannot be read: Ego_r's body is empty, and FableWin's has no direct call.
## Tracker dry run (tools/trackdry481.sh c1 c2; evidence/trackdry_c12.txt)
- apply_table: 0 misses, multi-target 1 -> 1, no new multi-target symbol.
- Status changes: split_fixable -> agree_pdb 8, nothing else moved.
- agree_pdb 31,131 -> 31,139; T1 1,704 -> 1,696.
- With c1 alone the change is +3 (013b8b5c, 008128f0, 00662410). The other c1 targets keep other wrong callers: 009e9f40 (0041735a),
  013bae1d / 013bae20, 0080cbf0 (008c6b20, held), 005d8e50 (007ed870) and 009e2590 (00756d00). The fold-back of 006c9350 left the
  totals unchanged.

## Hand-back
- Gate logs cited as work/... (pre, noaot, zs, strict, vland, actions.log) are copied into batches/c1/evidence and batches/c2/evidence.
- **Lander self-symbol check.** RESULTS `new` is the full decorated self symbol for every row (SELF_SYMBOLS.tsv, read from the
  compiled new object). With no `; target`, land_scripted's `obj_text(o, new)` then selects that exact function.
- **Ready:**
  - batches/c1: 8 ACCEPT;
  - batches/c2: 6 ACCEPT.
  Both are land_scripted run dirs with rows/, orig/, tests/ (c1: the 00595582 and 006c9350 q2 tests), head/payload.json, RESULTS.tsv (no `; target`: no
  binders), SELF_SYMBOLS.tsv, UNITS.tsv, TABLE_CHANGES.tsv, HAND_TABLE_CHANGES.tsv and evidence/.
- **Holds** (locks released):
  - c1_hold: 008c6b20, 00eed6b0;
  - c2_hold: 0057462c.
- **Locks:** NF485 holds exactly the 14 ACCEPT rows (LOCKS.txt).
- No target or table line is shared between c1 and c2, or with NF484's batches.
- **Debt (one T3 family line each):**
  - r3: bodiless declarations of classes that have a header (c1: CTCAIScratchpad, CTCInventoryItem, CTCDExplosion, CTCCreatureGroup,
    CThingCreatureBase; c2: CTCShop, LHNetworkLib::LHHttpHeaderStatus);
  - R481-6: MODEL member adds (c1 00595582).
- No header changes, so no equiv_check is needed.
- The oracle is not in the run dirs; rebuild it with `recheck.py`.
- **Conditional on rulings:**
  - R485-1 (address-of-temporary locator route): c1 007ed170, 007fbe50, 0095b280;
  - R485-3 (argument reorder): c1 006ac910;
  - R485-4 (R481-9 form for a member call): c2 00799120.
  If either is refused, pull those rows with their TABLE_CHANGES lines (the note column names the rows).

## Next (resume)
1. Long census runs for the c1 hold 00eed6b0 and the pulled 0079c640 / 007c3e90. Run each alone, with `--cap 600` and a
   longer vland timeout, or under a scope-token rule tightened to the row's own made-up scope.
2. 008c6b20 waits for NF484's lock on 0077cd50.
3. **NAME_FIXES:**
   - 0x004E0D7E / 0x004E424B self names -> `??1CBossDef@@UAE@XZ` / `??1CHeroMorphDef@@UAE@XZ`;
   - caller 0x0042DED5 -> GetHDMusicDir, which unblocks 0x006BE080.
4. The 13 generated rows that failed precheck need a nested-type or header route; that is not a caller respell.

## Housekeeping
- No git, and nothing written under /home/user/FableDecomp.
- Repo tools ran from work/rsroot and work/trk, with symlinked sources and copied oracles and catalog; name_gate ran with S=work/fakeS.
- NF485 stopped one process it had started, its own census vland, as described under c1 (work/actions.log).
- clean.py was used for every removal.
