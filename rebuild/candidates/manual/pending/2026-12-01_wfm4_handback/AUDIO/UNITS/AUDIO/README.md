# WM4AUDIO unit run AUDIO: 2 rows, one unit (0x00C0B060 + its EH funclet 0x01210EA7), with a header opt-in on libpk/CAudioParamBlock.h

## Landing
- Apply HEADERS_AUDIO.diff before the land stage. It is +8 / -0, all inside the new `FABLE_RETAIL_AUDIOPARAMBLOCK_GAIN_READERS`. The ported
  row will not compile without it.
- Apply relabel.tsv (0x00C0B060 -> CAudioParamBlock::GetGainValue) before any strict stage. The tests are in tests/, so the lander copies
  them.
- UNITS.tsv: both rows have unit value `00c0b060`. The funclet includes the parent's file, so the two land or hold together.
- The NEW rows (../../NEW) land after this run:
  - 0x00C0AF90 with verify_and_land;
  - then 0x01210E95, in a second call (it includes the parent's landed file; payload `funclet_offset: 0`, flags `/EHsc`).
  Their gates were graded on top of this unit's header and sources (overlay).

## 0x00C0B060: change and checks
**Change.** The HEAD row defined local models:
- PKCCriticalSection (a 6-field Win32 view), PKCProtectionInstance;
- `CUnprovenAngularChannel` and `CUnprovenAudioChannelBank` (with a placeholder `virtual void UnknownSlot0(){}`);
- dead `extern const float g_pi_0128f604...` declarations.

The new row instead includes libpk/CAudioParamBlock.h (CRampedParam from libpk/CFader.h) and libpk/PKCProtectionInstance.h, and
defines the slot-2 virtual `CAudioParamBlock::GetGainValue(unsigned long)`. Self respell:
`?ReadFirst@CUnprovenAudioChannelBank@@QAEMI@Z` -> `?GetGainValue@CAudioParamBlock@@UAEMK@Z`. Lock spelling: `g_lock_0143bb14` ->
`g_settingsLock` (the same address, an existing landed spelling; DEBT D-WM4AUDIO-1).

**Checks.**
- vland: HEAD ns RM PASS / st HEADER_POLICY -> new ns RM PASS / st RM PASS.
- Object: leaf RAW_EQUAL 193 B, 14 relocations under the map; every non-debug section EQUAL; `.drectve` EQUAL (evidence/objeq.txt).
- pk: HEAD 2 EQ -> new 2 EQ, 0 NEQ.
- name_gate: FAIL (9) -> PASS.
- Purity: genuine.
- laymove: 4 / 4 SAME_OFFSET.

## 0x01210EA7: change and checks
**Change.** The source keeps its include of the landed parent file. That file name still says CUnprovenAudioChannelBank: relabel does
not rename files (F-WM4AUDIO-3). The comment names the new parent. The test was the old row-local model pasted with a copy of the
body. It is now the parent's new test with its own pass pattern.

**Checks.** vland HEAD RM PASS -> new RM PASS, both modes. `.drectve` EQUAL.

## Table, tracker and evidence
- **Table.** No line is witnessed by either row. TABLE_CHANGES and HAND_TABLE_CHANGES are empty. `apply_table --dry` gives `{} misses 0`,
  multi-target 21 -> 21.
- **Tracker** (stage U alone, EXPECTED_MOVES.tsv): 0x00C0B060 and 0x01210EA7 standin -> agree_descriptive, 0 new splits
  (evidence/tracker).
- **Evidence:** evidence/ (text only). The gate summary is in ../../GATES.md.

## Two lander stages to expect
1. **land stage (before relabel).** land_scripted's recheck runs non-strict while the catalog still reads
   `CUnprovenAudioChannelBank::ReadFirst`. Graded that way: 0x00C0B060 RM PASS and 0x01210EA7 RM PASS. The only WARN is the
   non-blocking STANDIN_LEAF (catalog name v new self), which the relabel clears. The graded symbol is
   `?GetGainValue@CAudioParamBlock@@UAEMK@Z` = RESULTS `new`.
2. **post pk stage (land_check, no `--addrs`).** The self respell renames the per-TU `static` EH thunk: `__ehhandler$?ReadFirst...` becomes
   `__ehhandler$?GetGainValue...`. pk_all reads the new name as a "gained" NOADDR, leafref y / reach y line, and land_check's R524-1 test
   flags it, for 0x00C0B060 and again for 0x01210EA7 (the same TU).
   - It is not a new copy. It is the same static thunk, not pick-any, and the object's `.text$x` / `.xdata$x` sections are EQUAL to
     HEAD's under the rename map (evidence/objeq.txt).
   - With its address given it reads **EQ at 0x01210EAF**, and `$L` reads EQ at 0x01210EA7 (evidence/pk/pk_00c0b060_new.tsv,
     pk_01210ea7_new_addrs.tsv, addrs_*.tsv).
   - Without addresses: evidence/pk/*_noaddrs.tsv.
   - Any self respell of an EH-framed row meets this. Please clear it as the renamed thunk.
