# wfm4 AUDIO gates (WM4AUDIO, 2026-12-02; no landing marker during any counted grade)

## Scope and landing order
- **NEW rows:** 0x00C0AF90 (parent) and 0x01210E95 (its EH funclet).
- **Run dir `UNITS/AUDIO`:** one unit, value `00c0b060`, holding {0x00C0B060, its funclet 0x01210EA7}.
- **Header:** HEADERS_AUDIO.diff, opt-in only, +8 / -0.

Order:
1. UNITS/AUDIO with land_all: header, rows, relabel.
2. NEW 0x00C0AF90 with verify_and_land.
3. NEW 0x01210E95 with verify_and_land, in a second call, because it includes the parent's landed file. Its payload entry needs
   `funclet_offset: 0` and flags `/EHsc`.

Every NEW grade was taken with the unit's header and both parents' new sources in an overlay (FABLE_HDR_OVERLAY = work/ovl/include, which
also serves `../src/compiled/...` to the funclet rows). That is the state after step 1.

| gate | NEW 0x00C0AF90 | NEW 0x01210E95 | unit 0x00C0B060 | unit 0x01210EA7 |
|---|---|---|---|---|
| vland non-strict | RELOCATION_MATCH PASS (193 B) | RM PASS (8 B, block +0) | HEAD RM PASS -> new RM PASS | HEAD RM PASS -> new RM PASS |
| vland strict (HEADERS+LEAF+RELOCS) | RM PASS, no WARN | RM PASS | HEAD **HEADER_POLICY** -> new RM PASS | HEAD RM PASS -> new RM PASS |
| test (R-WFM4-1) | PASS 960 cases, row verbatim on the shared headers, 4 / 4 mutants FAIL | parent test, own pattern, PASS | PASS 960, 4 / 4 mutants FAIL | parent test, own pattern, PASS |
| name_gate | **PASS** with NEW/DESCRIPTIVE.tsv (DESC self; DEBT x5, incl. 0x0143BB14); without it FAIL (1) = the self only | covered by the parent TU (a funclet has no leaf to name) | HEAD FAIL (9) -> new **PASS** (DESC self, DEBT x4) | covered by the parent TU |
| purity | genuine (row + test) | genuine | genuine (HEAD and new) | genuine (HEAD and new) |
| pk_all `--leaf` (+`--addrs` for the EH block) | 2 EQ (`$L` 0x01210E95, `__ehhandler$` 0x01210E9D), 0 NEQ, 0 pick-any | same object as parent (symcmp RAW_EQUAL) | HEAD 2 EQ -> new 2 EQ (0x01210EA7 / 0x01210EAF), 0 NEQ, 0 pick-any | - |
| leaf HEAD v new | - | - | RAW_EQUAL 193 B, 14 relocations under the map {self, `__ehhandler$`, lock}; every non-debug section EQUAL | (same TU) |
| `.drectve` | EQUAL to HEAD sibling | - | EQUAL | EQUAL |
| laymove | 6 / 6 SAME_OFFSET v the pass23 model (m_gains 4, m_target 4, m_bAngle 48, sizeof 52 / 968, owner 964) | - | 4 / 4 SAME_OFFSET | - |

## Header (UNITS/AUDIO/HEADERS_AUDIO.diff)
- **Change.** +8 / -0, all inside `#ifdef FABLE_RETAIL_AUDIOPARAMBLOCK_GAIN_READERS`: two virtual declarations after SetSlot, in retail slot order.
  There is no layout change: the class has its vptr already, and sizeof stays 0x3C8.
- **Includer closure.** 0x00C0B130 GetPitch only (row and test). There is no header includer and no funclet / fold includer.
- **gcc-cpp exact.** It DIFFERs: the 8 added lines shift the `fable_static_assert_<__LINE__>` typedef names.
  - EQUIV_LOOSE reads 0 / 2 differing.
  - Planted control (`#ifndef` swap): 2 / 2 differing.
- **VC7.1 recheck of the includer** (the exact text differs), HEAD header v unit header, ns + st: all RM PASS.
  - Row object: symbols RAW_EQUAL, every non-debug section EQUAL.
  - Test object: 9 / 9 RAW_EQUAL.
  - This is the full closure, so it serves as the stratified sample too.
- **RHP37-3:** N/A (no new header).

## Definer link (UNITS/AUDIO/evidence/link; EXPECT.txt written first)
- **ext.** The 6 landed CAudioParamBlock rows' HEAD objects: ctor, dtor, SetSlot, GetPitch, GetGain, Update.
- **Census.** definers.py finds no landed definer of any symbol the new objects define. One object per TU, so funclet objects are excluded
  (GOTCHAS nf376).
- **Runs.**
  - A (ext + HEAD 0x00C0B060): 0 duplicates.
  - B (ext + new 0x00C0B060 + NEW 0x00C0AF90): **added 0**.
  - Control C (B + the 0x01210E95 object, a second copy of the parent TU): added 1, `?GetGainTarget@CAudioParamBlock@@UAEMK@Z`, as expected.

## Names
- **Selfs.** `?GetGainTarget@` / `?GetGainValue@CAudioParamBlock@@UAEMK@Z` are descriptive (DESCRIPTIVE lines for all 4 addresses). The class is the
  landed CAudioParamBlock, proven by the retail table read plus the landed ctor / dtor / SetSlot and the table line. There is no
  `Unproven`, `_<addr>` or placeholder spelling in any row or test of the unit.
- **Callees.** These are the landed selfs, unchanged:
  - `??0PKCProtectionInstance@@QAE@PAVPKCCriticalSection@@@Z` 0x00C0FFC0;
  - `??1PKCProtectionInstance@@QAE@XZ` 0x00C0FFE0.
- **Lock 0x0143BB14.** `?g_settingsLock@@3VPKCCriticalSection@@A` is an existing landed spelling, so name_gate reads DEBT and there is no split
  change (7 -> 7). See NOTES.md section 5, DEBT D-WM4AUDIO-1 and RN-WM4AUDIO-1 (non-blocking).
- **Float constants.** They are literals (`__real@` pool), so they bind no data spelling.

## Table, census, tracker, T3
- **Table.** No reloc_bindings line is witnessed by 0x00C0AF90, 0x01210E95, 0x00C0B060 or 0x01210EA7, so nothing is re-derived.
  - Every pair the rows emit is already in the table: the PKCProtectionInstance pair under 0x00C10B00, g_settingsLock under 0x00C14B50.
  - TABLE_CHANGES and HAND_TABLE_CHANGES are empty.
  - `apply_table --dry`: `{} misses 0`, multi-target 21 -> 21.
- **Old-spelling census** (full grep, UNITS/AUDIO/evidence/old_spelling_census.txt).
  - `?ReadFirst@CUnprovenAudioChannelBank@@QAEMI@Z` is emitted only by the two co-rows. It has no table line, and its self_symbols lines are
    replaced by SELF_SYMBOLS.tsv.
  - `g_lock_0143bb14` keeps its many other emitters and its table line (witness 0x00C10B00). Nothing is deleted.
- **Tracker sandboxes** (HEAD / U / U+NEW; EXPECTED_MOVES written first, evidence/tracker).
  - U: 0x00C0B060 and 0x01210EA7 standin -> agree_descriptive.
  - U+NEW: also 0x00C0AF90 and 0x01210E95 (no record) -> agree_descriptive.
  - Exactly the expected moves, **0 new splits**. 0x0143BB14 stays split_unknown with 7 spellings.
  - Totals: standin 8376 -> 8374, agree_descriptive 2098 -> 2102, every other status count equal.
  - Queue: line 10335 (the superseded ReadSecond spelling) reads open (F-WM4AUDIO-5).
- **T3.** No unit row and none of 0x00C0FFC0 / 0x00C0FFE0 / 0x0143BB14 / 0x01210E9D / 0x01210EAF is in T3_PORT_QUEUE.
  - Lines 3091 and 3092 (nf418; line numbers at the final regrade) name the relocation target 0x0122DEDC in column 4. They are pull_and_restore and not answered (NEW/T3_PULL.tsv,
    UNITS/AUDIO/T3_PULL.tsv).
  - Locks 0x00C0AF90, 0x01210E95, 0x00C0B060 and 0x01210EA7 are held by WM4AUDIO and released at hand-back.

## Lander notes (see UNITS/AUDIO/README.md)
- **land stage, non-strict, before relabel.** 0x00C0B060 and 0x01210EA7 read RM PASS. The only WARN is STANDIN_LEAF (the catalog name),
  which relabel.tsv clears.
- **post pk stage without `--addrs`.** The renamed static thunk `__ehhandler$?GetGainValue...` is a "gained NOADDR reach y" line. It is the
  HEAD thunk under the self rename (sections EQUAL), and it reads EQ at 0x01210EAF with its address given. The same holds for the NEW
  parent's thunk at 0x01210E9D.

## Rulings used
- **R-WFM4-1:** real tests on the shared headers, row text verbatim, instrumented stubs, behaviour checks, and mutants.
- **R-WFM4-2:** no PDB spelling exists for any name in the unit. The landed selfs of the callees are kept.
- **R-WFM2-DUP:** avoided. The kept source form emits no pick-any copy, so no pair forms (probe 2 would have added one; NOTES section 4).
- **New ruling:** none needed. RN-WM4AUDIO-1 is an optional confirmation of the lock pick.

## Final regrade at the current HEAD (2026-12-02 04:06-04:12Z, no landing marker; evidence/final_regrade.txt, evidence/tracker/final_moves.txt)
- **Inputs unchanged.** orig/ equals the repo source and test of both co-rows. libpk/CAudioParamBlock.h is unchanged, and so are
  CFader.h / PKC*.h / CString.h. The overlay equals the hand-back. head/payload.json equals a fresh recheck.py payload.
- **vland.**
  - NEW 0x00C0AF90 and 0x01210E95: RM PASS, ns and st.
  - Unit HEAD: ns RM PASS x2; st 0x00C0B060 HEADER_POLICY, 0x01210EA7 RM PASS.
  - Unit new: RM PASS x2 in both modes, and non-strict without relabel.
  - Includer 0x00C0B130: RM PASS HEAD and new; sections EQUAL.
- **name_gate.** NEW PASS (FAIL (1) without the DESCRIPTIVE file); co-row HEAD FAIL (9) -> new PASS. This was taken after the 04:02Z table
  change.
- **pk:** 2 EQ. **Objects:** 9 / 9 sections EQUAL under the map; `.drectve` EQUAL. **definers:** none. **apply_table --dry:** `{}`, 21 -> 21.
- **Tracker sandboxes re-run.** Exactly the 4 expected moves and 0 new splits. 0x0143BB14 stays split_unknown with 7 spellings.
- **T3.** Lines re-read and the numbers updated to 3091 / 3092. No T3 line names a unit row.
- No COORDINATOR_RULING.md is in the folder.
