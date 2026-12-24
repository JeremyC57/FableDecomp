# E1_THIN_3: 27 rows are thin rows of the file that already holds their function

Built at BASE with `respell_batch.py prep / build` (edits: `logs/edits.patch`). No function byte changes, no header changes.

**Problem.** These rows had a file of their own with an invented wrapper, a list class named by its address or an `operator delete` text around the body. In Fable.exe the compiler makes each function where a class table or a container is used, and a landed file already holds it under its real name.

**Change.** Each of the 27 rows includes that file and has no code of its own (Option S, owner ruling 2026-11-24). The file's object holds the function with the bytes and the call targets of Fable.exe. The included files do not change.

TABLE

**Names.** The new name of a row is the name the compiler gives the function in the unit. Other landed callers of 0x004302CD, 0x004519C2, 0x00512890, 0x005142E0 and 0x00C45070 still use another spelling for it (OTHERS); this kit does not touch them.

**Left out.** 0x0065D8D0: its unit 0x00660587 is also the user of a copy that differs (0x00659800 has the same one). It waits for the cure of 0x00659800.

**Compiler flags.** A thin row is compiled as its unit is. Three catalogue lines change for that (CATALOG_EDITS.tsv): 0x0042D191 and 0x004AD960 get `/Gr`, 0x00C55660 gets `/EHsc`. The other 24 rows had the unit's flags already.

**Checks.** CHECKS
