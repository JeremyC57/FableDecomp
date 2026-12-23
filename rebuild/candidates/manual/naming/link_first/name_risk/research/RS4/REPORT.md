# RS4: why landed functions' copies in other objects differ, and the edit that ends it
Snapshot 83b8c40e2a. Input 14,596 copies. With the comparison corrected (content behind file-private names) 11 are equal and 5 more differ: **14,590** worked on.

| state | copies | where |
|---|---|---|
| automatic, proven, can go now | 737 | HOME 122 (58 files), COPY 96 (83 files), CSPAWN 519 (one header line; reaches mostly account C's rows, agree with C) |
| automatic, proven, waits for owner question 2 | 525 | HOME_SAME 255 (48 files), HOME_DIFF 270 (101 files) |
| by hand | 612 | COPY_HAND 538, SPELL 74 (exact old/new names, not compiled) |
| open | 337 | 325 behaviour not decided, 12 names without a landed row |
| no edit: other bytes, same behaviour | 6,714 | needs only the landed row first in link order (owner question 1) |
| account C's ranges / account B's rows | 5,344 / 321 | COPIES_CAUSES.tsv, CAUSES.tsv, lists/C_*.tsv (not compiled) / FOR_B.tsv |

**Extra**: 683 strong rows clash only with *equal* copies (LNK2005, not in the input), WrapAngle 0x00C0B4C0 among them: HOME_EQUAL, proven, allowed by the rules as they are.

**Causes** (CAUSES.tsv, general cure each): inlining differs about 6,460; same text under other flags or pragmas 4,051 (no naming fault); other text, layout or local class about 3,715; other name inside 268; `delete` of an incomplete class 97. Behaviour against Fable.exe: 11,628 same, 2,400 differ, 562 not decided. 5,692 copies carry names no landed code uses (last column but reach).
**Coverage** of the 1,877 copies that edits close: 1 edit 28 %, 10 edits 41 %, 50 edits 53 %, 100 edits 59 %, 200 edits 65 %, 500 edits 81 %. The top 100 functions (TOP100.tsv) hold 7,705 copies (53 %).
**Link order**: link.exe keeps the first pick-any copy (tried, both orders). Today 765 functions get code that behaves differently, 97 of them used by landed code; with rebuild/oracles/link_order.txt 3 (none used). 151 double definitions stay.

## Checks
- PROVEN.tsv: every row an automatic edit changes was compiled; the 972 finished files were then compiled once more: 972 of 972 keep the own function equal to Fable.exe (address fields masked, callees by name). Where an edit failed it is in COPY_HAND or HOME_HAND with the reason.
- Header line: all 1,092 rows that include it compiled; no own function changed, 519 copies became equal. 0x00D17A80 is marked CHECK: its unused `??_G` differed before and still does.
- Deliberate mistakes found: compile check 40 of 40, emulator 145 of 150, comparison 600 of 600, link order 2 of 2. 20 random cases read against Fable.exe: 20 held.

## Pitfalls for editors
- `proven/<row>.cpp` is the whole file at the snapshot. If the row changed since (GROUPS.tsv counts, EDITS.tsv says STALE), run tools/batch.py again instead of copying. A file holds all edits of its row, also from another group.
- HOME ends the double definition, not the difference: the copy keeps its bytes. HOME_DIFF would turn a loud error into a silent choice: only after question 2 or after its copies are cured.
- Rule "Unused copies" (e), removal tried, was not done per copy for HOME.
- Deleting a caller's local copy rarely works: 415 of 452 tries failed, mostly because the row's own function changed: VC7.1 uses what it sees of the body. For the 107 GetSubDef/GetDef stand-ins the approved route is the GETSUBDEF_BODY form (EXTRA_RULES 2026-12-18, example 0x005D9A10).
- 8 order constraints cannot be kept (rings, 3 of them with real differences, the `CDynamicObjectHeap` constructors 0x00B48BE0/CB0/D80): work/cycles.tsv.

## Not done
Hand edits and spellings were not compiled; account C's lists neither. No link was run with the edits, no gate. "Same behaviour" rests on up to 90 random runs per function pair, not on proof.

## Correction (2026-12-23 16:32, found by account B): "differs" can be false for container functions
The emulator fills memory at random, so a vector may end before it begins and a tree is hardly ever ordered. For 0x00A96F00 the runs that "differ" used such vectors; with valid ones the copy in 0x00AE3C30 is the same (43 of 43 mistakes found). Correction (account B, 2026-12-23): the 43 of 43 is withdrawn, some of those mistakes were found on invalid containers only. B measures the counts again on valid memory; the verdicts "same" stand. Second correction (account B, 2026-12-23 17:00): a verdict "same" with all_blocks_run = no counts as NOT DECIDED. Four of them are wrong: the copies of CThingSearchTools::GetPBestThing (homes 0x00916F30, 0x00916FC0, 0x00965180) in 0x00917050, 0x009170B0 and 0x009652C0, and std::__copy 0x0070AD20 in 0x0070B1C0. "differs" for 0x00A96F00 is a false alarm: same in all three places (37 of 41, 38 of 43 and 36 of 40 mistakes found). Tool with valid containers: agents/B/state/emu_valid.py, results in HARMLESS.tsv beside it.
Before a copy of a vector, map, set or tree function is edited because of "differs", look at the failing run and repeat it with a valid container. "Same" for these functions needs the directed test of EXTRA_RULES.md ("What counts as shown").
