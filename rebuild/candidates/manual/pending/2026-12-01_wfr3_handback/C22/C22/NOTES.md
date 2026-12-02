# C22 (wfr3 closure pool, porter W3C22): notes

## For the coordinator (hand steps; no lane tool reads them)
1. No claim line `wfr3-C22` exists; land_check pre stops at holds on it (as C17 / C19 / C21). The screen stages pass
   (batches/C22/evidence/land_check_shape.txt, re-run after work/ was cleaned).
2. Units: 0x0089A070 + 0x0089A0E0 are one unit (UNITS.tsv unit 0089a070): 0x0057C2E6 closes only when both land. 0x00917AF0 + 0x00946E10
   are one unit (unit 00917af0): 0x00946E10 is not in the pool; the old-spelling census found it as the second landed emitter of the
   long-form ?RegisterIdleStateGroup@CTCIdleScheduler@@QAEXPAVCAIStateGroupBase@@J@Z pair, so the table delete needs both.
3. T3 lines 489 (nf302) and 961 (nf307) are answered by this batch: T3_PULL.tsv `close`. Line 628 names a relocation target whose spelling
   does not change: `keep`.
4. Tests: three edited tests are in batches/C22/tests/ (0x00899D50, 0x0089A070, 0x0089A0E0: the stand-in stub / mock class now spells the
   PDB member); the two InitStateGroup rows keep their self-contained HEAD tests (DEBT C22-D1).
5. Self lines: 0x00917AF0 / 0x00946E10's rebuild/oracles/self_symbols.tsv lines carry the bare leaf_given `InitStateGroup` with the full
   PDB symbol; the new rows' `// Leaf:` lines spell that same full symbol, so a landing self_symbols line changes only leaf_given (the
   symbol column, which the tracker reads, is unchanged; the dry run used the repo lines and saw no move for either row).
6. RULINGS_NEEDED: C22-R1 (u16 held on a strong same-TU NEQ stand-in), C22-R2 (u7 sizeof DIFF of a truncated row-local view onto the full
   header; members SAME_OFFSET).

## Result
- 28 units read or probed (VERDICTS.tsv, one reason each): **3 ported** (u2, u7, u8), 2 header_lane (u1, u17), 23 held, 0 not_naming.
- One land_scripted run dir, `batches/C22/`, 5 rows: 0x00899D50 (u2), 0x0089A070 + 0x0089A0E0 (u7), 0x00917AF0 + 0x00946E10 (u8).
- Tracker dry run (trkrun.sh: base, then new with the spec + TABLE / HAND files via apply_tables, one session, both REPO_STABLE with the
  same stamp a76c2d00...; evidence/trkdiff_C22.txt, trk_stable.txt): exactly the three moves of EXPECTED_MOVES.tsv, written first
  (evidence/expected_written_before_run.txt): 0x006D8770, 0x0057C2E6, 0x00801920 split_fixable -> agree_pdb. No other status change,
  0 new splits. Counts: agree_pdb 32,995 -> 32,998; split_fixable 3,556 -> 3,553.

## Routes (every row is rename-only by the object test, evidence/proof_C22.txt: one undefined-symbol rename, all non-debug sections equal)
- u2 0x00899D50 CGameScriptInterface::ResetPlayerCreatureCombatMultiplier: the extern "C" __fastcall stand-in Sub_ResetExperiencePickUpMultiplier
  is gone; engine/CTCHeroExperience.h (FABLE_RETAIL_CTCBASE, _DEF_CLASS_BASE, _STLP_LIST, FABLE_RETAIL_CTCHEROEXPERIENCE,
  FABLE_RETAIL_BED_GLOBAL_UPDATE_PASS29, the landed 0x007EC710 / 0x006D8770 opt-ins) is included after engine/CPlayerManager.h so the
  shared includes' preprocessed text is unchanged; engine/ETCInterfaceType.h replaces the row-local empty enum (the row's CVectorMap
  specialisation keys on it). Call: static_cast<CTCHeroExperience*>(pEntry->second)->ResetExperiencePickUpMultiplier().
- u7 0x0089A070 / 0x0089A0E0 ChangeHeroMoralityDueToTheft / Picklock: the CGSI*MoralityStats stand-ins (SetMorality, m_Morality +0x28) are
  CTCHeroStats (interface 4 = TCI_HERO_STATS): engine/CTCHeroStats.h with FABLE_RETAIL_CTCHEROSTATS_MORALITY (Morality +0x28 public,
  SetMorality declared), same include placement as u2. laymove: Morality SAME_OFFSET 40 / 40; sizeof 44 v 476 (DEBT C22-D3, C22-R2).
- u8 0x00917AF0 CAIStateGroup_CleanHouse::InitStateGroup and 0x00946E10 CAIStateGroup_WanderAroundShops::InitStateGroup: the row-local
  CTCIdleScheduler (RegisterIdleStateGroup(CAIStateGroupBase*, long)) is engine/CTCIdleScheduler.h (FABLE_RETAIL_CTCBASE); the literal
  is cast to the forward-declared EIdleStateGroup as six landed rows do (0x00914BC0, 0x00938F20, 0x00939130, 0x009395A0, 0x009365E0,
  0x00918480). Both rows had no `// Leaf:` line: added with the tracker's self_leaf (no self change).

## Gates (batches/C22/evidence; every row took the full gates)
- vland --recheck-landed HEAD and new: RELOCATION_MATCH / PASS for all five on both sides (vland/vland_C22{h,n}.txt). Strict (r449d, strict/): HEADER_POLICY on both sides for all five (not worse; DEBT C22-D2).
- objcmp: leaves RAW_EQUAL 86/86, 107/107, 107/107, 89/89, 82/82, relocation offsets equal; `.drectve` equal; the Leaf is a symbol the new
  object defines (exact) for all five (SUMMARY.txt). Defined-symbol sets HEAD = new (syms/*_diff.txt), vt/dtor defs 0 / 0.
- name_gate HEAD -> new: 6 -> 5, 10 -> 8, 10 -> 8, 7 -> 5, 6 -> 4 (no worse; better).
- purity: genuine on both sides; no __asm / naked / _emit / volatile in rows or tests (purity.tsv).
- pk_all --leaf on every new object: NEQ 0 (pk/); no gained copies (defined sets equal).
- Definer link (expected counts written first, link_C22_expected.txt): C22 0 / 0, C22def 0 / 0 (all three PDB references resolve
  against the definers' HEAD objects 0x006D8770 / 0x0057C2E6 / 0x00801920), C22plant 1 / 1 (ChangeHeroMoralityDueToTheft), as stated.
  Not predicted: the watch pattern `SetMorality@` also lists the definer 0x0057C2E6's own unresolved callee ?SetMorality@CTCHeroMorph@@QAEXM@Z
  on both sides of C22def.
- Callee pairs: differential (callee/*_diff.txt: exactly the one pair of each row) and absolute (rederive.tsv: each deleted line GONE,
  each new PDB pair tabled under another witness: 0x007EC710, 0x0057D1A4, 0x00914BC0 (NF517: no add)).
- Old-spelling census (census/oldspelling_census.txt; mangled token and source spellings over rebuild/src/compiled, include, tests):
  the u2 / u7 stand-ins appear only in their batch rows (and the batch rows' HEAD tests, replaced); the long-form RegisterIdleStateGroup is
  emitted by 0x00917AF0 and 0x00946E10 (both in the batch) and only declared, never called, by 0x00919440 / 0x00919510. So 4 deletes,
  no rewitness, no add (TABLE_CHANGES.tsv); HAND_TABLE_CHANGES.tsv is header only.
- apply_table --dry on a sandbox copy cmp-equal to the repo table: delete 4, misses 0, multi-target 21 -> 21.
- Hash-keyed lists (hash_lists.txt): no batch address in datum_witnesses / einit_anchors / einit_thunks; no landed file includes a batch source.
- T3 (T3_SCAN_full.txt: rows and every relocation target, every column, with and without 0x): lines 489, 628, 961 only (T3_PULL.tsv). No
  batch row is in a T3 column 2 / 3, a HEADER_QUEUE line, an open claim or a live lock of another owner.
- Layout: laymove r3 (layout/), u7 only (the one modelled member that moved).

## Not ported (VERDICTS.tsv has one reason each)
- header_lane: u1 (C22-F1, CTCHeroExperience::GetVisibilityMultiplier), u17 (C22-F2, CTCInventoryItem::IsStockItem).
- held after a passing probe: u5 (second emitter 0x0065A5BB, unmeasured: C22-F3), u16 (strong same-TU NEQ stand-in, C22-R1; second
  emitter 0x007ED560: C22-F4). Drafts and first-pass evidence in held/.
- held on the T3 / claim / self screen: u3, u4, u6, u9, u10, u14, u19, u20, u21, u22, u24, u25, u27, u28 (binders in T3 columns 2 / 3, an
  open claim); u11, u15 (identity research); u12, u13, u26 (the binder's own self moves or is a stand-in); u18, u23 (whole-row migrations).

## Process notes
- Tools are C21's, copied with the folder name changed (tools/); added tri22.py (tracker triage) and link22.sh.
- LANDING_IN_PROGRESS existed once (07:20, the C20 landing) during my reading; I took no base, lock, copy or compile while it existed and
  checked it before every lock, orig/ copy, probe, pair run, HEAD-object compile, link and tracker step afterwards.
- At most two compile jobs ran at a time (the two u7 probes); every grade ran under timeout 900.
- Locks (LOCKS.txt) taken before each draft, all released at the end. No rm, rmdir, sleep, kill, git, or writes outside this folder.
  Compile dirs, objects, payload oracles and the tracker dumps were removed with clean.py; at most one tracker dump existed at a time.
