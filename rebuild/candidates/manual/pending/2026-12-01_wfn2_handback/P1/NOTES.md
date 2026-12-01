# WN2A — wfn2 POOL_1 (15 rows) — 2026-12-01

Verdicts (VERDICTS.tsv; every row probed, probe parity lines in evidence/probes.txt): ported 4 / held 6 / header_lane 5 / not_naming 0.

- ported (batches/W1, 4 units, each its own unit, kind `-`): 0x0071AB20, 0x00705190, 0x00787C0C, 0x00798310
- header_lane: 0x00614000, 0x00614230, 0x00615E10 (F-W2A-1, overlay proven: ov/traits/engine/CTCInventoryMap.h + drafts/), 0x00574647, 0x0057469F (F-W2A-2)
- held: 0x005BF77D, 0x006A23E0, 0x0076EA60 (same-TU stand-in / inline bodies load-bearing: removal probes DIFFER), 0x0064A1AE (respell
  grades RELOCATION_MATCH but R502-2: see below, F-W2A-3), 0x0075A530 (near miss, one x87 operand order: F-W2A-7), 0x00794C10 (VC7.1
  does not finish the include block: F-W2A-8)

## Run dir batches/W1 (land_scripted)
No header change (no includers). At the end orig/ sources are cmp-equal to the repo files, and orig/ sources + tests equal the
head/payload.json snapshot (recheck.py read of the repo at the 5-row runpair). Tracker base agree_pdb 32,762 (fresh run, REPO_STABLE stamp 0e5ee27e.. unchanged across base and W1 runs).

Gates (evidence under batches/W1/evidence/):
- vland --recheck-landed HEAD v new (runpair481): RELOCATION_MATCH both sides, all 4.
- strict r449d HEAD v new: 00787c0c and 00798310 HEADER_POLICY -> RELOCATION_MATCH; 00705190 and 0071ab20 HEADER_POLICY both sides (their
  row-local models, unchanged). Never worse.
- objcmp (SUMMARY.txt): leaf RAW_EQUAL + RELOC_OFFSETS_EQUAL (0071ab20 244/244, 00705190 168/168, 00787c0c 12/12, 00798310 30/30),
  DRECTVE_EQUAL, vt/dtor definer sets equal (0/0). `# leaf` lines name each row's self (R508-5).
- pk_all --leaf on every new object: 0 NEQ on all 4 (HEAD 0 too). The only gained copies are class-key / namespace respells of inline
  accessors, NOADDR with leafref n / reach n, none in reloc_bindings.tsv or self_symbols.tsv (gained_accessors.txt), each raw-equal to the
  HEAD copy it replaces (r505_3.txt, R505-3):
  - 00705190: ?GetTCGraphicAppearance@CThing@@QAEPAVCTCGraphicAppearance@NGraphicAppearance@@XZ (FableWin PDB spelling; HEAD's `U` key was in
    no set) and ?GetGraphicAppearance@CTCCarryable@@QBEPAV..@@XZ;
  - 0071ab20: ?GetGraphicAppearance@CThing@@QBEPAVCTCGraphicAppearance@NGraphicAppearance@@XZ (row-local helper; old spelling in no set either).
- name_gate like for like: 0071ab20 13 -> 12 (the split_fixable 0x004C11F0 line gone; no line gained), 00705190 3 -> 1 (left:
  SHARED_HEADER_AVAILABLE CTCCarryable, as HEAD), 00787c0c 3 -> PASS, 00798310 3 -> 1 (left: the free stand-in self, as HEAD).
- laymove r3 (layout/laymove.tsv, 9 lines, all numeric): SAME_OFFSET for 00787c0c m_active -> Active 88; 00705190 CTCCarryable ParentThing /
  sizeof; 0071ab20 CTCGraphicAppearance -> NGraphicAppearance::CTCGraphicAppearance sizeof 1 = 1, CThing PGraphicAppearance 100 and sizeof
  104. Three DIFF lines, each a HEAD method-only / pad stub against the full retail header class, with no sizeof use and no member read in
  the body beyond the SAME_OFFSET lines (RN571-4 form), retail size from struct_layouts_egor:
  CTCTrapBase 89 -> 96 (asserted CTCTrapBase.h; Egor 108 less three STLport vectors x4), CTCUnholyPower 4 -> 208 (asserted; Egor 220 less
  map 4, vector 4, CWillButtonHelperTimer 4), NGraphicAppearance::CTCGraphicAppearance 1 -> 92 (0x5C asserted under
  FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT; Egor 116 less two maps x4 and two lists x8). 00705190 takes MOVEMENT for exactly this
  reason: without it the header view is truncated (sizeof 12), which RN570-4 bars; STATIC_FOCAL makes the header take its CEngineGraphic.h
  branch instead of the quarantine global CTCGraphicAppearance.
- definer link with planted control (link_W1.txt; expected stated before the run in link_W1_expected.txt): sets = the 4 rows + the target
  definers 0x00787BF1, 0x00794AC0, 0x004C0C80, 0x004C11F0 + one copy of 00787c0c per set. HEAD 1 dup (the old self), new 1 dup
  (?ManualReset@CTCTrapBase@@QAEXXZ), nothing else; the new set resolves every rebound name (only ~CTCUnholyPower's own _Rb_tree::_M_erase
  callee stays unresolved, on both sides).
- callee pairs differential (callee/*_diff.txt: exactly the rebound call per row) and absolute (callee_abs.txt: every new callee is the
  target's SELF or tabled; the two __real literals of 0071ab20 are NOT_BOUND on both sides, unchanged).
- table re-derive (rederive.txt) and apply_table --dry (apply_table_dry.txt): replace 2, delete 2, misses 0, multi-target 21 -> 21. Deletes
  are NF517: (?Reset@CTCTrapBase@@IAEXXZ, 00787bf1) is tabled under 0x00787BFE and (GetStaticFocalPosIfLoaded NGraphicAppearance QBE,
  004c11f0) under 0x0071AD20. HAND_TABLE_CHANGES: header only.
- old-spelling census (census.txt): source pre-screen + HEAD compiles of every hit, llvm-nm with a new-spelling control; no other landed
  object emits @Cleanup@8, ?CTCUnholyPower_dtor@@.., the QAE pointer GetDummyObjectAssumingObjectAt or the global
  ?GetStaticFocalPosIfLoaded@CTCGraphicAppearance@@QAE_NPAVC3DVector@@@Z (0071AD20 / 004BBF00 / 004C10E0 compiled).
- tracker dry run (tracker/trkdiff_W1.tsv; trk_sandbox25 against a same-tree base): exactly 5 SPLIT_CLOSED, derived from this dry run --
  0x004C0C80, 0x004C11F0, 0x00787BF1, 0x00787C0C, 0x00794AC0 split_fixable -> agree_pdb (agree_pdb 32,762 -> 32,767; split_fixable 3,696
  -> 3,691); 0 new splits. Two CHANGED lines (__real@3fb33333 0x01265AAC, __real@44100000 0x01265AB0 enter as agree_unverified) are a sandbox
  artifact: record_bindings records every relpair, while HEAD binds the same literals untabled. They are not stated moves (wfn1 P1 note, same case).
- T3 (T3_PULL.tsv, evidence/T3_SCAN.txt over the rows and every HEAD / new relocation target): 5 lines -- close nf302 0x004C11F0 (523)
  and nf309 0x00787BF1 (1308); pull_and_restore nf303 0x004C73D0 (797), nf303 0x0099B510 (827), nf404 `0x0099B510 0x0099EAE0` (3117),
  each a target whose spelling W1 does not change.

## 0x0064A1AE (pulled from W1 after the 5-row gates)
The NF544-1 respell (drafts/0064a1ae.cpp: row-local `class CTCEnemy { static bool __fastcall AreThingsAllies(const CThing&, const CThing&); }`,
the declaration the landed 0x00744D00 / 0x0090F110 / 0x00936A60 already use) grades RELOCATION_MATCH, leaf RAW_EQUAL 301/301, and the
5-row dry run closed 0x0076D4F0. It is held under R502-2: the row is strict-debt (HEADER_POLICY both sides) and pk_all --leaf on its new
object keeps three leaf-referenced NEQ copies (LowerBound 0x004365B0 64 v 60, the AreThingsEnemies stand-in 0x0076D2F0 24 v 356,
IS_THING_ALIVE<CThingPlayerCreature> 0x0043DBF0 18 v 21); HEAD has the same three (plus the AreThingsAllies stand-in, 24 v 176), and
the object is not identical to HEAD, so RHP13-2 does not apply. Its name_gate also went 16 -> 16 by trading the split_fixable line for a
gained SHARED_HEADER_AVAILABLE CTCEnemy, which is not RN-W1A-2's like-for-like case. Evidence kept in evidence/0064a1ae_w1/; F-W2A-3.
After the pull the batch-level gates were rerun for the 4 rows (laymove, definer link, callee_abs, rederive, apply_table, tracker, T3).
The per-row gates (runpair, strict, objcmp / pk / syms, name_gate) are the 5-row run's results with 0x0064A1AE's lines removed (each is
per-object; head/payload.json was filtered the same way).

## Things the coordinator should know
- 0x00787C0C's self moves to the PDB ?ManualReset@CTCTrapBase@@QAEXXZ (the spelling the landed 0x008D9650 already binds), so 0x00787C0C
  itself closes too. The HEAD tests are standalone and unchanged (no edited tests).
- 0x00798310's self stays the free stand-in ?CTCUnholyPower_scalar_deleting_destructor@@..; only its destructor callee moves.
- 0x0071AB20 and 0x00705190 keep row-local models (reason on record: /Zs zi0071ab20 C2011; 00705190's CTCCarryable as HEAD); the callee
  declarations are header-exact (NF544-1). The full CTCEmoteIcon.h port stays queued (F-W2A-9).
- Pool premise checked: each of the 15 old callee spellings has exactly one reloc_bindings line, witnessed by its pool row.
- No descriptive names: every new self, callee and table symbol is in Ego_r + FableWin; the renamed accessor GetTCGraphicAppearance is
  FableWin only (one PDB), and the two row-local helper accessors are in no set (DEBT.tsv, R505-3). relabel.tsv is empty (no catalog relabel); RULINGS_NEEDED: none.
- tools/PATCHES/t3scan571.py.note: the one glob change to my t3scan copy.
- Lock owner WN2A; locks released (LOCKS.txt). Disk ran at 170-450 MB free; work/ was cleared after each stage with clean.py.
