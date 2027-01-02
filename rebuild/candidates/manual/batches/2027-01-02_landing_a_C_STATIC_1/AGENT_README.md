# C_STATIC_1: the three micro thread functions use one active thread again

Three rows, one object. The builder proves them on e4ceb9473b. No name, header, flag or table changes.

## The fault that crashes

- In Fable.exe the variable PActiveScript 0x013CA894 is a file static of lib_microthread.obj. Three functions use it: SwitchToMicroThread 0x009D87F0 sets it, MicroThreadReturn 0x009D8690 and MicroThreadDetails::MicroThreadStackSize 0x009D8890 read it.
- Our three rows each declared it `static` in an object of their own. In a link that gives three variables. Only the one in 0x009D87F0 is ever set.
- **Shown in a run** (logs/separate_objects.txt): the three objects of the head, linked with the new test, crash with a read of address 0. MicroThreadReturn runs when a thread ends, so in a game linked from these objects the first script thread that ends would do the same.
- Our own test builds did not have this fault: the link tool (agents/A/WIP/LK2/gen_data.py, gen_vars.py) joins private variables of one address into one, here `__lkvar_013ca894`. The sources have it, and so does every build without that tool.
- GetActiveMicroThread 0x009D8620 reads the variable too. It has no row, so nothing changes for it. A row for it belongs into this unit.
- No check saw it, because the bytes and every address are equal in all three rows, and a static name cannot clash in a link.

## The cure

- 0x009D87F0 holds all three functions and the one static. 0x009D8690 and 0x009D8890 become thin rows of it (Option S).
- The variable has to stay static: 0x009D87F0 is not equal with an extern one. That is why it is a unit and not a shared declaration.
- The source of PActiveScript as a static of lib_microthread.obj is Ego_d.pdb (one PDB; the record is quoted in the rows). Ego_r.pdb and FableWin.pdb name all three functions.

## How many more there are

I looked through all 51,657 objects for static variables that several objects use at the same address of Fable.exe. There are 12; this kit cures one. (Seven more stand in unnamed namespaces; each object gives them the same value, and nothing writes them.) Six belong to ImeUi.cpp and come next. Five are constants; there each object has its own initializer with the same expression, so no value is wrong. The count covers the address fields of each row's own functions.

## Tests

- The three old tests were models: none ran the object. The new test runs the unit: six switches between three threads, two of which end. It is the same text for each row, because the three functions have to agree on the active thread.
- All three pass with the kit's objects (logs/tests_run.txt). With one object of the head alone all three fail to link, because each lacks the other two functions (logs/tests_head.txt); with the three head objects together the program crashes, as shown above.
- One instruction changed at a time (logs/changes.txt): 17 changes in the three functions, 16 rejected. The one that passes moves an alignment instruction (`lea ebx,[ebx]` in 0x009D8690).

## Checks

```
build: 3 rows proven, 0 renames, 3 leafeq, 0 self respells, 0 table lines, 0 predicted moves (tracker check: matches (0 moves)), 0 lines left
3d: orphan_check rc 0 ; orphan check: 0 symbols lose their last address
strong-definition pre-check: 3 row objects, 3 self hits compiled, 0 clashes, 0 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
OWNLINK C_STATIC_1: 3 owner objects: new rc=0 LNK2005/LNK1169 lines=0; HEAD rc=0 LNK2005/LNK1169 lines=0; gained 0
CALLTARGETS C_STATIC_1: 13 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
strict leaf + headers: 3 / 3 MATCH or RELOCATION_MATCH with PASS
KIT_TESTS C_STATIC_1 3 rows, 0 not PASS
PKGATE C_STATIC_1 PASS
KIT_C_STATIC_1_PRECHECK_PASS
```

- Every used function of the three new objects is equal to Fable.exe in bytes and call targets. One unused copy differs, `vector<unsigned char>::resize(unsigned int)` (home 0x004861DF). The object of 0x009D87F0 had it before; the two thin rows include that file and so have it too now. PK_DEBT.tsv and a `// Pick-any:` line in both rows name it. It does the same as Fable.exe (rebuild/oracles/link_order_first.tsv, "same"), and nothing calls it (logs/copies.txt).
- home_change.py --report: 3 rows measured, 3 unchanged. The output is in logs/home_report.log.
- Stage hash b427c14051680873a2363cf0681de411134dd513 (6 files), the sha1 of the lines "path, tab, sha1" in FILES.tsv.

## Not checked

- The game was not built or started with these files, and no plain link of all objects was made. The stack switch itself (0x009D8650, hand-written assembly) is a stand-in in the test.

## Landing

- Queue subject: `land: the micro thread functions share one active thread; separate objects each had their own`
- Body: `SwitchToMicroThread, MicroThreadReturn and MicroThreadStackSize use the file static PActiveScript. In three objects each had its own copy, and a thread that ended read a null pointer. They are one object now, as in Fable.exe.`
