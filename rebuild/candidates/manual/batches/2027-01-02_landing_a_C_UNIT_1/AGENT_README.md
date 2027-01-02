# C_UNIT_1: 20 script groups become one unit each, and 13 tests that checked nothing are real tests

This is the pilot for the script groups. 33 rows become thin rows of 20 existing units. The 20 units do not change. For 8 of the units the kit changes only the test. The builder proves these 41 rows on 00e573e0cf. No compiler flag, header or table changes.

- **The fault:** 23 functions were strong in two to five of the 53 files of these groups (logs/doubles.txt). All copies are equal to Fable.exe, so nothing behaved wrongly, but a plain link stops at them. With the kit each group is one unit, and the link of step 7b with these 20 units has no duplicate (logs/ownlink_unit.log).
- **Why one unit:** the PDB puts all functions of a group into the same original object, register_scripts.obj, and into the same script file. Each unit holds every function of its group, equal to Fable.exe with every call target.
- In the 33 new objects every function that has an address is equal to it. Nine functions there have no address. They stand only in the five thin rows of 0x00E16E00, byte for byte as in the object of that unit at the head (logs/copies.txt).
- "10 HEAD debt" below comes from the same unit: its object at the head already holds pick-any copies of 0x00CDDAB0 and 0x00CDDAE0, and now its five thin rows are the same object.

| Unit | New thin rows |
|---|---|
| 0x00CDD330 | 0x00CDD590 |
| 0x00CDE330 | 0x00CDDBC0 |
| 0x00CDF060 | 0x00CDEFB0 |
| 0x00CE1A00 | 0x00CE6C80 |
| 0x00D1DDE0 | 0x00D1DF00 |
| 0x00D28F70 | 0x00D29080 |
| 0x00D43360 | 0x00D43430 |
| 0x00D51EE0 | 0x00D51E20 |
| 0x00D7DD60 | 0x00D7DC90 |
| 0x00DC0150 | 0x00DC0090 |
| 0x00CF1890 | 0x00CF17F0, 0x00CF18B0 |
| 0x00CFBCA0 | 0x00CFBC00, 0x00CFBCC0 |
| 0x00D02B10 | 0x00D02A70, 0x00D02B60 |
| 0x00D04960 | 0x00D048C0, 0x00D04970 |
| 0x00D243D0 | 0x00D24330, 0x00D24490 |
| 0x00E205D0 | 0x00E1E880, 0x00E1E940 |
| 0x00E33580 | 0x00E334C0, 0x00E37310 |
| 0x00E38370 | 0x00E382C0, 0x00E38380 |
| 0x00EDF370 | 0x00EDF2B0, 0x00EDF380 |
| 0x00E16E00 | 0x00E16D10, 0x00E16DB0, 0x00E16DC0, 0x00E16DD0, 0x00E16DE0 |

## Tests

**13 tests only printed the pass line and would have passed with any object.** They are 5 thin rows and 8 units. All 13 are real tests now. Five more thin rows, whose tests ran a copy of the function, now run the object too, so that each of the eight shapes of group has at least one.

- All 18 pass with the row's own object.
- One instruction changed at a time, 88 changes in all, 87 rejected (logs/changes.tsv): 20 of 21 in the 13 that were empty, 67 of 67 in the other five. Each of the 18 tests rejects at least one. Before the kit none of them could reject a change, because none ran the object.
- The one change that passes is in 0x00E33580, an empty function with one argument: `ret` in place of `ret 4`. The tool changes no return in the other rows, so these tests are not shown to notice a wrong stack clean-up. The comparison with Fable.exe does.
- Five of the 18 are empty functions: 0x00E16DC0, 0x00E16DD0, 0x00E33580, 0x00E38370 and 0x00EDF370. They have only the return, which the tool does not change, so a store was put in front of it.
- With the head's own objects 13 of the 18 pass, because those functions were equal already. The other five do not link, because those objects lack the unit's other functions (logs/tests_head.txt). So these tests show that the function is right, not that the kit was needed.
- The five replaced copy tests (0x00CDD590, 0x00CDDBC0, 0x00CDEFB0, 0x00E1E880, 0x00E382C0): I read the old and the new ones side by side, and everything the old ones check is in the new ones. This is from reading, not measured.
- The builder notes that the test of 0x00E1E880 declares CPersistContext itself although engine/CPersistContext.h exists. It is two lines: the linker takes no other name for the template `Transfer<bool>`, so the test has to define it. Later groups with an OnPersist get the same note.
- The sizes that the tests expect come from the PDB layout, not from the object.

**The tests of the other 23 thin rows run a copy of the function, as before.** They say nothing about the object: 0x00CE6C80, 0x00CF17F0, 0x00CFBC00, 0x00CFBCC0, 0x00D02A70, 0x00D02B60, 0x00D048C0, 0x00D04970, 0x00D1DF00, 0x00D24330, 0x00D24490, 0x00D29080, 0x00D51E20, 0x00D7DC90, 0x00DC0090, 0x00E16D10, 0x00E16DE0, 0x00E1E940, 0x00E334C0, 0x00E37310, 0x00E38380, 0x00EDF2B0, 0x00EDF380.

The same holds for the tests of the 12 units that are not in the kit.

## What it cost

One compile at a time, while another agent was building.

| Step | Seconds |
|---|---|
| Compile the 53 rows fresh | 18 |
| Generator: judge all groups of the table | 10 |
| Generator: judge the 20 groups again with fresh objects, run their 53 tests, write the files | 18 |
| Write the tests | less than 1 |
| Run the 18 tests against 88 changes | 84 |
| Builder, 41 rows, of this about 120 for compiling | 146 |
| Strong-definition scan (run twice) | 52 and 59 |
| Link of step 7b, 20 objects (the head: 41) | 1 |
| Strict comparison | 35 |
| The 41 tests through the gate's program | 32 |
| Call targets, slots and package gate | 98 |
| Pre-check, with the wait for its turn | 74, of this 34 for the pre-check itself |
| All steps from the builder on | 510 |

The tests that the script wrote without hand work. In the kit are only the 18 named above.

| Old test | Tried | Right at once | Seconds for each row: run | Seconds for each row: changed instructions |
|---|---|---|---|---|
| Empty, this kit | 13 | 13 | 0.3 | about 2, one to four changes |
| Runs a copy, the 53 rows | 40 | 34 | 0.3 | about 10, on average 11 changes |
| Empty, all groups the generator accepts | 326 | 321 | 0.3 | being measured |

The 29 tests of the 34 that are not in the kit rejected 323 of 323 changes, in 290 seconds.

The six of the 40 that need hand work: 0x00CE1A00, 0x00CE6C80, 0x00E334C0 and 0x00E37310 have one more member with a constructor or destructor, 0x00E205D0 and 0x00E16E00 are functions of their own kind.

## Checks

```
build: 41 rows proven, 0 renames, 23 leafeq, 0 self respells, 0 table lines, 0 predicted moves (tracker check: matches (0 moves)), 0 lines left
3d: orphan_check rc 0
strong-definition pre-check: 41 row objects, 226 self hits compiled, 0 clashes, 10 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
OWNLINK C_UNIT_1: 41 owner objects: new rc=0 LNK2005/LNK1169 lines=0; HEAD rc=145 LNK2005/LNK1169 lines=21; gained 0
CALLTARGETS C_UNIT_1: 119 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
strict leaf + headers: 41 / 41 MATCH or RELOCATION_MATCH with PASS
KIT_TESTS C_UNIT_1 41 rows, 0 not PASS
PKGATE C_UNIT_1 PASS
KIT_C_UNIT_1_PRECHECK_PASS
```

- home_change.py --report: 41 rows measured, none changes from strong to pick-any or back. The output is in logs/home_report.log.
- Objects linked in step 7b: one for each unit, 20 in all, in the gate's order (logs/ownlink_unit.log).
- Stage hash dadd29e37e21afa2426f7458afc1ac1189bafcfb (51 files), the sha1 of the lines "path, tab, sha1" in FILES.tsv.

## Not checked

- The game was not built or started with these files, and no plain link of all objects was made.
- No test here is shown to notice a wrong stack clean-up, see above.

## Landing

- Queue subject: `land: 20 script groups are one unit each, and 13 empty tests check their function now`
- Body: `33 rows of the quest scripts become thin rows of the unit of their class, so 23 functions are no longer defined twice. 13 tests that only printed their pass line are replaced by tests that run the row's own object, and 5 more rows get such a test.`
