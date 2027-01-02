# C_UNIT_2: 75 script groups become one unit each, 75 functions are no longer defined twice

120 rows become thin rows of 75 existing units. The units do not change; for 67 of them the kit changes the test. The builder proves these 187 rows on bca071c162. No compiler flag, header or table changes. logs/groups.tsv has one line for each group: unit, thin rows, PDB file.

- **The fault:** 75 functions were strong in more than one file of these groups (logs/doubles.txt). All copies are equal to Fable.exe, so nothing behaved wrongly, but a plain link stops at them. The link of step 7b with the 75 units has no duplicate (logs/ownlink_unit.log).
- **Why one unit:** the PDB puts all functions of a group into the same original object, register_scripts.obj, and into the same script file (17 files in this kit). Each unit holds every function of its group, equal to Fable.exe with every call target.
- **Retail's copies stay** (owner's rule of 2 January 2027; logs/retail_copies.txt):
  - 1060 definitions of 259 names go out of the thin files. Names among them that stand at two or more addresses in Fable.exe: **0**.
  - Rows without a function of their own in the unit: **0** of 195. Rows that share one function: **0**.
  - 90 of the names have no address in our tables, so the first count says nothing about them.
- In the 120 new objects every function that has an address is equal to it (logs/copies.txt).

## Tests

| | Rows |
|---|---|
| Test only printed its pass line, now runs the object | 48 |
| Test ran a copy of the function, now runs the object | 136 |
| Thin row that keeps its old test, which runs a copy | 3 |

- All 184 new tests pass with the builder's objects (logs/tests_run.txt).
- One instruction changed at a time (logs/changes.tsv):
  - All 48 tests that were empty: 72 of 72 changes rejected.
  - A sample of 8 of the other 136, two for each shape of test: 82 of 82 rejected. The shapes with one more member, new since C_UNIT_1, have only one row each here (Alloc1, sdtor1).
  - Each row tried rejects at least one change.
- No change passes. The tool changes no return in a function with a body, so the tests are not shown to notice a wrong stack clean-up. The comparison with Fable.exe does.
- With the head's own objects (logs/tests_head.txt) 94 of the 184 pass, because those functions were equal already. 90 do not link, because those objects lack other functions of the unit, and 0 fail. So these tests show that the function is right, not that the kit was needed.
- Before the kit none of these 184 tests ran the object. The 136 old copy tests are 5 different texts once addresses and class names are taken out. I read one of each against the new form: everything it checks is in the new test. This is from reading, not measured.
- The builder notes 10 times that a test declares CPersistContext itself although engine/CPersistContext.h exists: the linker takes no other name for the template `Transfer<T>`, so the test has to define it.
- The sizes that the tests expect come from the PDB layout, not from the object.
- Thin rows that keep the old test: 0x00CFA320, 0x00D2F6B0, 0x00D50650.
- Units that stay out of the kit, with their old test: 0x00CE15B0, 0x00CF6890, 0x00CF9350, 0x00D12C20, 0x00D21010, 0x00D21B10, 0x00D34440, 0x00D3B390.
- Each of these 11 rows has another length or other callees than the form that was tried; logs/test_forms.txt has the line for each.

## What it cost

One compile at a time, while another agent was building.

| Step | Seconds |
|---|---|
| Compile 195 rows fresh | 55 |
| Judge the groups, run the old tests, write the files | 49 |
| Write and run the new tests | 67 |
| 154 changed instructions in 56 rows | 195 |
| Builder | 667 |
| Scan for strong definitions, first time | 211 |
| Link of step 7b, 75 objects | 2 |
| Strict comparison | 142 |
| Tests through the gate's program | 137 |
| Call targets, slots and package gate | 402 |
| Lost names, class tables | 194 |
| Pre-check | 73 |
| All steps from the builder on | 2044 |

## Checks

```
build: 187 rows proven, 0 renames, 90 leafeq, 0 self respells, 0 table lines, 0 predicted moves (tracker check: matches (0 moves)), 0 lines left
3d: orphan_check rc 0 ; orphan check: 0 symbols lose their last address
strong-definition pre-check: 187 row objects, 714 self hits compiled, 0 clashes, 0 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
OWNLINK C_UNIT_2: 187 owner objects: new rc=0 LNK2005/LNK1169 lines=0; HEAD rc=145 LNK2005/LNK1169 lines=113; gained 0
CALLTARGETS C_UNIT_2: 549 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
strict leaf + headers: 187 / 187 MATCH or RELOCATION_MATCH with PASS
KIT_TESTS C_UNIT_2 187 rows, 0 not PASS
PKGATE C_UNIT_2 PASS
KIT_C_UNIT_2_PRECHECK_PASS
```

- home_change.py --report: 187 rows measured, none changes from strong to pick-any or back. The output is in logs/home_report.log.
- Step 3d ran with the cured script, which writes the kit's tables with the gate's own step 3. On this kit it finds no lost name. I respelled one name in a copy of the tables: it sees the name lose its address, the old script does not. A run that ends with rc 1 is shown only by ED7's refused kit.
- The head moved after the build, to 1f3da5a154. No source of the kit and no name of its units in the two tables changed; the one changed header it reads got a declaration behind a switch that no file here sets (logs/head_moved.txt).
- The generator refuses all 14 groups with a planted fault (logs/generator_controls.txt).
- Stage hash 69f0828a18f1088b77d927f6f9423cae68090307 (304 files), the sha1 of the lines "path, tab, sha1" in FILES.tsv.

## Not checked

- The game was not built or started with these files, and no plain link of all objects was made.
- The 128 replaced copy tests outside the sample were not tried against changed instructions.

## Landing

- Queue subject: `land: 75 script groups are one unit each, 75 functions are no longer defined twice`
- Body: `120 rows of the quest scripts become thin rows of the unit of their class. 48 tests that only printed their pass line and 136 tests that ran a copy are replaced by tests that run the row's own object.`
