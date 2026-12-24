# Wrong and short class tables (A's sweep, full list of 2026-12-24 20:13 UTC): order and rules for all builders

Source: rebuild/candidates/manual/naming/link_first/agents/A/table_sweep_2026-12-24/ (README, ALL_FAULTY.tsv, SLOTS.tsv, LENGTH.tsv).
Sorted for us: $S/research/sweep/GROUPS2.tsv (order 1 to 3, builder, group, class, fault, table, name, slots in Fable.exe, slots of ours, wrong rows).
2,205 tables, 3,047 rows. All rows are claimed for C. ASK_A is void: ED2's drafts are ours too (agents/A/FROM_ED2_2026-12-24, unproven drafts).

| Builder | Groups | order 1 (class A, wrong slots) | order 2 (class A, only length) | order 3 (class B) |
|---|---|---|---|---|
| CB1 | UI, LIBPK | 75 tables, 168 rows | 263, 273 | 68, 69 |
| CB2 | MODE, IPTR, ACTION | 54, 93 | 114, 199 | 261, 382 |
| CB3 | CTC, SCRIPT | 163, 297 | 156, 212 | 147, 186 |
| CB4 | DEF, AISTATE, OTHER | 70, 131 | 378, 558 | 456, 857 |

Kits that are built or in pre-check go first. Then order 1, then 2, then 3.

Rules
1. Read slots and length in Fable.exe yourself; A's list is the start, not the proof. The length ends before the first word that is no address in .text, or the next table that anything refers to.
2. **By class, not by row.** One shared header with the whole virtual list behind a switch (off by default, line-neutral) cures every row of the class. Take ALL rows that hold the table, also those listed for class B: one short copy left is enough for a wrong table, because the linker may keep it.
3. Names and order of the virtual functions come from the PDB class record, checked against the slots of Fable.exe.
4. After the kit no table it touches may differ in a slot or in length, in any row. The README names each table with slots before and after. A compares again.
5. A kit that touches such a row for another reason cures its table in the same pass, or the README says why not.
6. All rules on copies hold as always (6b: 0 CLASH, 0 outside copies that differ).
7. STUB slots and tables of abstract bases last.
8. **By tool, not by hand.** CB3 makes the tool (header list from the PDB record, local class out of the row, compile, compare row bytes + every slot + length + copies, print only what does not come out). Until it is measured, write by hand only the kits that you have already begun.
Size: about 80 rows per kit; one pattern in one header family up to 130.

Checking tools (CB4, asked by main; both only read):
- `python3 $S/lanes/CB4/r/vt.py OBJ...`: every class table of an object against Fable.exe: slots, length, names. Kinds: OTHER, PURE, STUB = wrong call; NOHOME = name without a landed row; SHORT = Fable.exe has more slots. `vt.py -t VA` prints a table of Fable.exe with the landed names. New home names that are not landed yet: `addr=name` lines in r/vt_names.txt. Needs `source $S/lanes/CB4/cb.sh` (FABLE_EXE).
- `python3 $S/lanes/CB4/r/vtreadme.py KIT`: README table of a built kit, slots at HEAD against now. Reads lanes/CB4/in/KIT and lanes/CB4/b/KIT/_work/obj (.head.obj, .new.obj); another lane copies it and changes the path L.

Tools: vtgate2.py (gate step 6; needs W, FABLE_ROOT, FABLE_EXE) checks slots and length of a table together (A, 20:19 UTC). The gate refuses a new short table; a landed row passes with HEAD verdict or better, and the README must name such a table.

Length, correction (CB1, checked by main): A's "slots in Fable.exe" is too small for some tables (CMenuEntry 117, really 157; CText 111, really 151), because bytes in code looked like a reference into the table. Compare with rebuild/manifest/rtti-vtables-full.tsv; where the two differ, read the table in Fable.exe and check whether the reference is a real instruction.
One row, one kit: a row that holds two faulty tables goes into the kit of the row's own class, which cures both (CB2's proposal).

List renewed 20:35 UTC (A corrected the lengths, all agree with rtti-vtables-full.tsv now): 2,164 tables, 2,944 rows. GROUPS2.tsv is made from it.

21:05 UTC: GROUPS2.tsv has 14 more tables with order 4 (abstract bases that A found later, ADDED_BASES.tsv): last group, with STUB. Do not cure one alone when you edit a row that holds it for another table: take it along.

OWNER, 2026-12-24 (chat): "You can do the wrong tables first". So this order is final:
1. Kits already in a build, pre-check or gate are finished first.
2. Then the table kits, order 1, 2, 3, 4 of GROUPS2.tsv.
3. Kits that only fix names wait until the tables are done, unless a table needs the name (a slot whose home has a made-up name).

## The table tool (CB3, 24.12. 22:00 UTC)

`(nohup setsid env -i HOME=$HOME PATH=$PATH nice -n 19 bash $S/lanes/CB3/r2s/tabtool.sh FOLDER TABLES.tsv > FOLDER.log 2>&1 & disown)`

- FOLDER: your own work folder, made at the first run (about 100 MB, mostly hard links). Never start it in $S/lanes/CB3. A lock lets one run at a time through on this machine; a second one waits.
- TABLES.tsv: one line per table, `address<tab>name<tab>slots<tab>row,row,...`, that is columns 6, 7, 8 and 10 of GROUPS2.tsv. Take ALL rows of a table. DEF tables are left out (CB4's generator).
- Time at a load of 20: about 20 s for each row, 60 to 70 rows in 25 minutes. Take 40 to 80 rows a run.
- The head is that of CB3's tree (first line of the log). Your build on the newest head proves everything again.

What it does: takes the whole virtual list from the PDB class record, checks it against the slots in Fable.exe, writes it (1) into the row's class, (2) better, into the shared header `engine/<Class>.h` behind `FABLE_RETAIL_VT_<CLASS>` (off by default) and takes the local class out of the row, (3) makes deleting destructors thin rows of the constructor's row. Then it checks with cl: bytes and callees of the row's own function, every slot and the length (vtgate2.py), new copies that differ, step 6b (strong definitions), and every includer of a changed header with the switches off.

Results in FOLDER/out:
- `REPORT.txt`: one line for each row (OK and how, or the first reason why not), then `TABLES`, `ROWS`: "right" and "right after a rename" are counted apart.
- `src/<row>.cpp`, `hdr/engine/*.h`; `PAIRS.tsv`: lines for HAND.tsv; `STRONG.txt`: CLASH lines, each one must be cured before a build.
- `RENAMES.tsv`: homes whose landed name is not the PDB's (home, old name, PDB name, PDBs, calls in Fable.exe, slots, rows). A slot counts as right only with the real name on the home's row. Rename the home in the same kit and send main the list first: one home may serve several groups.
- `INCLUDERS.txt`: text and preprocessor output of the includers of each changed header.

By hand, when a row does not come out: `FOLDER/handsrc/<row>.cpp` (a source of your own, checked like the others), `FOLDER/hand/engine/<Class>.h` (a header with a switch that the tool cannot find), `FOLDER/hand/defs.tsv` (`class<tab>switch`, always set for rows over that class). Then run again.

`LANE=$S/lanes/CBn python3 $S/lanes/CB3/tools/tokit.py FOLDER KIT TABLES.tsv` puts the wholly right tables into in/KIT (src, hdr flat, NEW, rows.txt, MODEL.tsv, KIT.tsv, HAND.tsv, LEFT_TOOL.txt). in/KIT is made anew for src, hdr and tests. New and changed headers need a claim before the build.

What usually stays for the hand: a constructor and a deleting destructor that do not fit one file (the destructor is inline in the class: put its body into the header or both functions into one file); constructor lists that the header's class refuses; a new header has only the virtual functions and the members, so add other members that a row calls.
Not found by the tool: made-up names inside the rows, records (LABELS, DESCRIPTIVE), README text.

22:0x UTC, LENGTHS: five tables are one slot too long in GROUPS2.tsv and rtti-vtables-full.tsv, because the word behind them is text: 01239abc CThing 46, 0125b1c4 CTCSoundPlayer 28, 0125be0c CTCBase 28, 01267720 CModeSad 12, 0129b388 CThreadedFileCallback 3. Write the right length, never an extra slot. A is asked to correct the gate; if step 6 stops one of these five for its length, tell main.
LENGTHS, all of them (CB3): the rule "the last word counts only if it is a function start in rebuild/manifest/functions.tsv", run over every table of GROUPS2.tsv, gives 26 tables that are listed too long, not five; the words behind each are text (UTF-16 or ASCII), and none is a landed row. List with the right numbers: research/VT_LENGTHS.tsv. In all other tables of the list every word is a function start. The table tool and research/vtlen.py use the rule now.

21:50 UTC: A has corrected the 26 lengths in the manifests and its list (d3cddee114). GROUPS2.tsv is made from it: 2,149 tables, plus 14 of order 4. Merge that head before a gate of 0124a994, 01244678 or 0122e65c.
