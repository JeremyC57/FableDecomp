# C32X run s2ci (in place): 0x00C1BAB0 respelt GetGroup -> GetPitchSendFaders, its two callers recompiled, and the shared play-parameter header declared `struct` (land BEFORE s2c)

**Shared-header edit** (`rebuild/include/libpk/CSoundPlayParameters.h`, `class` -> `struct`): approved in principle by the coordinator on condition that every landed source and test reaching the header is unchanged. That check is done: see "Header check" below (61/61 SAME, 61/61 PASS). Everything else in this run is an ordinary in-place respell.

The Codex row s2c 0x00C20580 (CSoundPlayParameterOverride::ApplyTo) would create two new splits:
- 0x00C1BAB0: the landed self and its callers 0x00C12940 / 0x00C27D80 say `GetGroup`, while ApplyTo calls it `GetPitchSendFaders`.
- 0x00C20580 itself: landed StartEvent 0x00C12940 binds ApplyTo with a struct record (`AAU`), while the shared libpk header says `class` (`AAV`).

**Names (evidence).** The libpk record has no PDB, but its accessors carry Ego_r PDB fields:
- `LHA::CEventPlayOptions` is WhichParams / WhichCallbacks / WhichGainSendFaders / WhichPitchSendFaders, then Params (`LHA::CResourceOptions`).
- `LHA::CResourceOptions` is Gain, Pitch, PitchVar, MinDist, MaxDist, Priority, LoopCount, GainSendFaders (ushort), PitchSendFaders (ushort), Group (uint), Interruptable, Probability.
- The override record's second 16-bit mask (+6) masks the 0x00C1BAB0 value in both landed CMaskedChickenSign::MergeByteD and ApplyTo, so 0x00C1BAB0 reads PitchSendFaders.
- Group is the 32-bit read at 0x00C1BAC0. That address is already split; this run leaves it alone.
- The shared header (Codex pass 32 text, already in HEAD) already declares `unsigned short GetPitchSendFaders() const`.

| Row | Change | Bytes vs HEAD's object (work/ccpair.sh) | Grades plain / strict (HEAD) | Test |
|---|---|---|---|---|
| 0x00C1BAB0 | self `?GetGroup@CSoundPlayParameters@@QBEGXZ` -> `?GetPitchSendFaders@CSoundPlayParameters@@QBEGXZ`; now built on `libpk/CSoundPlayParameters.h` (`return PitchSendFadersCode;`) instead of a local record model | SAME, 6 B | MATCH / **MATCH** (HEAD MATCH / HEADER_POLICY) | landed test, unchanged, PASS |
| 0x00C12940 | local accessor and call renamed (StartEvent self unchanged) | SAME, 912 B, one relocation renamed at +0x215 | RELOCATION_MATCH / HEADER_POLICY (= HEAD) | landed test, unchanged, PASS |
| 0x00C27D80 | local accessor and call renamed (self unchanged) | SAME, 53 B, one relocation renamed at +0x11 | RELOCATION_MATCH / HEADER_POLICY (= HEAD) | landed test, unchanged, PASS |

- **Strict grades.** 0x00C1BAB0 rises to strict MATCH on the shared header. 0x00C12940 and 0x00C27D80 keep HEAD's strict HEADER_POLICY (SHARED_HEADER_AVAILABLE): they keep their landed local record models. No gate is lowered. Moving them onto the header is a separate rework.
- **Tests.** The three tests are unchanged and are the landed model-only tests (existing debt, not new).
- **0x00C27D80's `// Leaf:` line is a truncated prefix** (`?MergeByteD@CMaskedChickenSign@@`), unchanged from HEAD. HEAD's self_symbols line resolves it to `?MergeByteD@CMaskedChickenSign@@QAEXGG@Z`; this run keeps that line (no SELF_SYMBOLS line for 00c27d80) and RESULTS names the full symbol. The byte proof (evidence/CCPAIR.txt) compares that full symbol.

## Header change (HEADERS.tsv) -- ruling needed
- `rebuild/include/libpk/CSoundPlayParameters.h` goes from `class CSoundPlayParameters` to `struct`. New text: `include/libpk/CSoundPlayParameters.h`; HEAD text: `orig/include/` (identical to the refreshed HEAD).
- Why struct: the landed selfs that spell the record use U (0x00C12940 StartEvent, 0x00C35770 FillPlayParameters, 0x01211031, 0x0121176f), as do reloc_bindings' witnesses 00c12940, 00c12cd0, 00c2e2b0 and 00c0e870. The only V spellings are 00c267e0's own local `class` model (its 0x00C0E870 / 0x00C35770 lines, already split under other names). No PDB set names the record.
- Who it affects (corrected 2026-12-12; my first premise, "no landed file turns it on", was wrong): the header is reached through 10 libpk headers (CSoundPlayParameterOverride, CPKVoiceParams, CPooledResource, CSoundEventManager, CAmbientEvent, CCustomDriver, CSoundEventStartParams, CUnprovenSoundWorld_00c1c460, SoundPosition, SoundPositionTransforms). A transitive `#include "..."` walk over rebuild/src, rebuild/tests and rebuild/include (work/incwalk.py, macros ignored, so a superset) finds 58 landed sources (33 rows plus 25 Unwind rows that include a parent source) and 27 tests: 61 addresses (evidence/HEADER_WALK.tsv). No landed file reaches both this header and libpk/CScriptHost.h, so CScriptHost.h:65 is left as it is.
- About 50 pending Codex pass-32 files define the macro (rows 00c20580 and 00c61d10, and the respell/ set 00c1b9c0..00c1bd10, 00c12940, 00c12cd0, 00c16310, 00c164b0, 00c203a0..00c20560, 00c27ba0..00c27d80); they were written against it; s2c's Codex Leaf said `AAV` and is respelt `AAU` in s2c.
- s2c was graded against this header (tools/mkrun.sh with `C32X_OVL`).

## Header check: every landed source and test that reaches the header (evidence/HEADER_CHECK.tsv)
In-place check run `s2ck` (the 61 addresses, sources unchanged, only the struct header overlaid). Graded head and new with fx/grade.sh, then every object compared whole with work/objfull.py: every section's bytes (.debug$* and .drectve skipped), every relocation (offset, type, target name), every symbol (name, section, value, class).
- Row objects: 61/61 bytes SAME and names SAME. No external name changes (no V -> U anywhere), no leaf changes.
- Test objects: 46 SAME. The other 15 differ only in `.rdata` path strings (`__FILE__`: the head and new builds sit in different directories); masking the `Z:\tmp\...` strings makes them equal, and the only other difference is the `$SG` string offsets in 01212472's test. No code or relocation differs.
- Tests: 61/61 PASS at HEAD and PASS with the struct header.
- Grades are identical head -> new for all 61 (plain / strict). 012114f4 and 0121154e read DIFFER in this lane both before and after (an Unwind graded against its parent's 242 / 163 B function; HEAD's landed grade is not touched).

## Landed includer: Unwind 0x0121176F
`global_Unwind0121176f_0121176f.cpp` includes the 0x00C12940 source (its object is the parent's). Compiled once against the new 00c12940 text (include redirected): SAME as HEAD's object, 789 B at base flags, one relocation renamed (GetGroup -> GetPitchSendFaders at +0x1c3) (x/unw: work/ccpair.sh). 0121176f is not a reloc_bindings witness for 00c1bab0 and its test is model-only, so nothing else changes. No landed source includes 00c1bab0 or 00c27d80.

## Other declarations of the record
- `libpk/CScriptHost.h:65` declares `CreateDriver(struct CSample*, const class CSoundPlayParameters&)`. That elaborated `class` would mangle V in a TU that sees it before the struct header. No landed TU includes both headers; the CScriptHost.h includers do not see the definition. A later touch could respell it `struct`; this run does not.
- Codex pass 32 Leaf lines that spell V: `rows/00c20580` (respelt U in s2c) and `respell/00c12940` (not used: s2ci keeps the landed U leaf). So the choice is between this struct header and Codex's V spelling; every landed self and binding except 00c267e0's local model is U.

## Stale declarations (no object effect; listed, not changed)
Landed 0x00C27BA0, 0x00C27BC0, 0x00C27BF0 and 0x00C27D40 declare `unsigned short GetByteD() const; // 0x00C1BAB0` in their local models but never call it (no relocation, no reloc_bindings line). They emit nothing for 0x00C1BAB0, so no table or tracker effect. The coordinator may respell the comment-declarations to GetPitchSendFaders at any later touch; this run does not edit them (no-op for the bytes).

## Files
- RESULTS: 3 ACCEPT.
- SELF_SYMBOLS: 2 adds (HEAD has no self_symbols line for either): 00c1bab0 with its new symbol, 00c12940 with its unchanged symbol. 00c27d80 keeps HEAD's line (no line here).
- relabel / CATALOG_CHANGES: 00c1bab0 -> CSoundPlayParameters::GetPitchSendFaders.
- DESCRIPTIVE_CHANGES: 1 add, basis `one-source:egor-pdb-fields`.
- TABLE_CHANGES: ONE `replace` (GetGroup -> GetPitchSendFaders at 00c1bab0) with an EMPTY witness. apply_table.py (read: `for i in idx[(old, tg)]: rows[i] = [new, tg, wit or rows[i][2]]`) rewrites both witness lines (00c12940, 00c27d80) and keeps each line's witness.

## Checks
- gained: 0 holds (evidence/GAINED.txt).
- postpk: s2ci alone OK, all 3 (evidence/POSTPK.txt); s2ci + s2c checking s2c OK (runs/s2c/evidence/POSTPK_group.txt).
- Tracker:
  - s2ci alone: 00c1bab0 agree_unverified -> agree_descriptive (evidence/TRACKER_SIM.tsv).
  - With s2c (evidence/TRACKER_SIM_GROUP.tsv): 2 moves (00c1bab0, 00c20580 -> agree_descriptive), 0 new splits. The other listed family addresses are split before and after (they only gain spellings).
  - All four S2C runs together (evidence/TRACKER_SIM_ALL4.tsv: s2ci, s2c, s2di, s2d): 4 moves, 0 new splits.
- tabsim (s2ci then s2c): 0 misses.
- deflink over s2ci's three new objects and s2c's object: 4 definers, 0 duplicates (evidence/DEFLINK_s2ci_s2c.txt).
- evidence/ holds no Python traceback (grepped); no banned text.

## T3_PORT_QUEUE lines settled
None (case-insensitive grep: no line).
