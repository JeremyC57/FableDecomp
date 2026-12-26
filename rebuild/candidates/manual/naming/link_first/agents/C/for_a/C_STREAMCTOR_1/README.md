# C_STREAMCTOR_1: the three constructors of CMemoryDataInputStream in the source file of the data streams, 34 rows

Account C link-first kit, follow-up of C_STREAMTAB_1. DRAFT: there is no kit build yet. respell_batch.py asks harmless_copy.py about the copy below, and that refuses it until its line stands in rebuild/oracles/slot_copy.tsv at HEAD. Only the coordinator writes that list; this kit does not touch it. The whole kit is built after that. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

**Three constructors.** 0x00994930 `(const void*, unsigned long)`, 0x00995EE0 `(const CMemoryDataOutputStream&)` and 0x00995F50 `(const CCharString&)` are written in the file of 0x00993B50, lib_data_stream.cpp, where both PDBs have them. Their own files become thin rows of that file. The names do not change. Before, each file had local copies of the class and of its bases, and its class table 0x0123675C had one slot of eleven, a made-up `v00`.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x0123675C | `CMemoryDataInputStream` | 11 | 1 (three constructors), - (others) | 0 | 11 | 0, the copy below | 34 rows |

The nine other class tables of the file are as at HEAD: right, with all slots.

**Shared header.** engine/CMemoryDataInputStream.h gets the switch `FABLE_RETAIL_CMEMORYDATAINPUTSTREAM_OPENSTRINGSOURCE`, off by default: the declaration of `OpenStringSource(const CCharString&)`, which both PDBs have. It is expanded in 0x00995F50 and Fable.exe has no copy of it. The file of 0x00993B50 sets it, and two switches that the header already has (`_CHARSTRING`, `FABLE_RETAIL_WAD_ADD_FILE_PASS24`) for the other two constructors.

**30 rows join without a change of their own.** They are the landed thin rows of 0x00993B50. Their objects hold what the file holds, so the copy below is in them too, and each has its own line.

**The copy that differs (open work, not accepted as right).** The three constructors store the class table 0x0123675C, so the object has to hold the deleting destructor of the class, slot 0. The compiler writes it with 36 bytes, with `~CDataStream` expanded, because the body of 0x00993B10 stands in the same file. The home 0x00485420 has 30 bytes and calls it.
- Slot 0 of 0x0123675C is the only wrong line in all tables of the object (`logs/vt_00993b50.expected`).
- The link keeps the home: in rebuild/oracles/link_order.txt 0x00485420 is line 3850 and 0x00993B50 is line 33135. The pair to keep in this order is 0x00485420 before 0x00993B50.
- Both do the same: `logs/control/CMemoryDataInputStream_G.emu_valid.txt`, 60 runs with the flags 0 to 3 and 31 states of the stream, all blocks of home and copy run (3 of 3 each), 4 of 4 planted mistakes found in each. Run again on this file with `logs/control/emu_stream.py`.
- Owner, 2026-12-26: "Allow both if retail supports them"; EXTRA_RULES, section "a differing copy in a slot of a class table", has the count in Fable.exe.
- One line per row in DIFFCOPY_REF.tsv, DIFFCOPY_OK.txt and VT_ACCEPT.tsv, 34 each; the hash of the copy is the same in all.

**Tests.** Six tests change; all 34 were run with the new text and pass.
- 0x00994930, 0x00995EE0, 0x00995F50: the old tests checked a copy of the constructor that stood in the test. The new ones run the row's own code and read every member of the object after it, with an empty source too for the last two.
- 0x00405FA0, 0x009944A0, 0x009971E0: these link the whole file, which now names three more virtual functions of `CMemoryDataInputStream` and `CCharString::NullChar`; they get stand-ins for them. Their checks are unchanged.

## 2. Checks of the draft

All on my own trial objects of head 620602b887, not on a kit build.
- Own bytes: 31 rows compiled alone equal Fable.exe. The three constructors, whose thin rows read the file as it stands in the tree, were read in the object of 0x00993B50: equal, 48, 110 and 85 bytes, with the same call targets.
- Step 6b (`strongdef_check.py`): 34 row objects, 170 self hits compiled, 0 clashes; 0 outside copies listed.
- Step 7b (the text of land_check.sh): 34 owner objects linked, 0 LNK2005 symbols or definers gained.
- Copies: 1,258 equal; the 34 that differ are the copy below, one in each object.
- `harmless_copy.py check` for each of the 34 rows: refused for one reason only, the missing line of slot_copy.tsv (`logs/trial/hchk.out`).
- Hash of the copy: `FABLE_ROOT=$PWD python3 -B tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/harmless_copy.py hash '??_GCMemoryDataInputStream@@UAEPAXI@Z' 00993b50.obj`, on the object of rebuild/src/compiled/00/99/CDataInputStream_CDataInputStream_00993b50.cpp compiled from this draft's stage files with the row's flags in the catalog.

**The link order list.** 17 rows of this kit are thin rows (14 at HEAD, 3 with this kit) but still have a line of their own in rebuild/oracles/link_order.txt: 0x00405FA0 (line 108), 0x00994400, 0x00994430, 0x009944A0, 0x00994570, 0x00994700, 0x00994780, 0x00994930, 0x00994B40, 0x00995EE0, 0x00995F50, 0x00996990, 0x00996A40, 0x00996D80, 0x00996F30, 0x009971A0, 0x009971E0. By EXTRA_RULES a thin row has no line, its object is that of the row it includes. With a line `harmless_copy.py` takes such a row for a source file of its own: one line of slot_copy.tsv for 0x00993B50 then does not serve it, and 0x00405FA0 would stand before the home 0x00485420. In a simulation in memory with these 17 lines left out and one listed line for 0x00993B50, every condition holds for all 34 rows (`logs/trial/hsim3.out`). The kit does not edit link_order.txt; that is the coordinator's.

## 3. Cures tried

- Cures tried for 0x00405FA0 0x00485420: this row is a thin row of 0x00993B50 and has no object of its own in the link; the same tries, with the same result.
- Cures tried for 0x00993AF0 0x00485420: this row is a thin row of 0x00993B50 and has no object of its own in the link; the same tries, with the same result.
- Cures tried for 0x00993B10 0x00485420: this row is a thin row of 0x00993B50 and has no object of its own in the link; the same tries, with the same result.
- Cures tried for 0x00993B20 0x00485420: this row is a thin row of 0x00993B50 and has no object of its own in the link; the same tries, with the same result.
- Cures tried for 0x00993B50 0x00485420: the three constructors in a file of their own, where the copy is equal but the file holds pick-any copies beside five strong homes of 0x00993B50 and two other copies that differ (0x00996EA0, 0x00996ED0); inline_depth(2) at the end of the file, which changes eight other functions and leaves the copy as it is.
- Cures tried for 0x00993E00 0x00485420: this row is a thin row of 0x00993B50 and has no object of its own in the link; the same tries, with the same result.
- Cures tried for 0x00993E50 0x00485420: this row is a thin row of 0x00993B50 and has no object of its own in the link; the same tries, with the same result.
- Cures tried for 0x00994400 0x00485420: this row is a thin row of 0x00993B50 and has no object of its own in the link; the same tries, with the same result.
- Cures tried for 0x00994430 0x00485420: this row is a thin row of 0x00993B50 and has no object of its own in the link; the same tries, with the same result.
- Cures tried for 0x009944A0 0x00485420: this row is a thin row of 0x00993B50 and has no object of its own in the link; the same tries, with the same result.
- Cures tried for 0x00994570 0x00485420: this row is a thin row of 0x00993B50 and has no object of its own in the link; the same tries, with the same result.
- Cures tried for 0x00994700 0x00485420: this row is a thin row of 0x00993B50 and has no object of its own in the link; the same tries, with the same result.
- Cures tried for 0x00994780 0x00485420: this row is a thin row of 0x00993B50 and has no object of its own in the link; the same tries, with the same result.
- Cures tried for 0x00994930 0x00485420: this row is a thin row of 0x00993B50 and has no object of its own in the link; the same tries, with the same result.
- Cures tried for 0x00994B40 0x00485420: this row is a thin row of 0x00993B50 and has no object of its own in the link; the same tries, with the same result.
- Cures tried for 0x00995DC0 0x00485420: this row is a thin row of 0x00993B50 and has no object of its own in the link; the same tries, with the same result.
- Cures tried for 0x00995DF0 0x00485420: this row is a thin row of 0x00993B50 and has no object of its own in the link; the same tries, with the same result.
- Cures tried for 0x00995E70 0x00485420: this row is a thin row of 0x00993B50 and has no object of its own in the link; the same tries, with the same result.
- Cures tried for 0x00995EE0 0x00485420: this row is a thin row of 0x00993B50 and has no object of its own in the link; the same tries, with the same result.
- Cures tried for 0x00995F50 0x00485420: this row is a thin row of 0x00993B50 and has no object of its own in the link; the same tries, with the same result.
- Cures tried for 0x00996990 0x00485420: this row is a thin row of 0x00993B50 and has no object of its own in the link; the same tries, with the same result.
- Cures tried for 0x00996A40 0x00485420: this row is a thin row of 0x00993B50 and has no object of its own in the link; the same tries, with the same result.
- Cures tried for 0x00996AF0 0x00485420: this row is a thin row of 0x00993B50 and has no object of its own in the link; the same tries, with the same result.
- Cures tried for 0x00996B30 0x00485420: this row is a thin row of 0x00993B50 and has no object of its own in the link; the same tries, with the same result.
- Cures tried for 0x00996BE0 0x00485420: this row is a thin row of 0x00993B50 and has no object of its own in the link; the same tries, with the same result.
- Cures tried for 0x00996D80 0x00485420: this row is a thin row of 0x00993B50 and has no object of its own in the link; the same tries, with the same result.
- Cures tried for 0x00996EA0 0x00485420: this row is a thin row of 0x00993B50 and has no object of its own in the link; the same tries, with the same result.
- Cures tried for 0x00996ED0 0x00485420: this row is a thin row of 0x00993B50 and has no object of its own in the link; the same tries, with the same result.
- Cures tried for 0x00996F00 0x00485420: this row is a thin row of 0x00993B50 and has no object of its own in the link; the same tries, with the same result.
- Cures tried for 0x00996F30 0x00485420: this row is a thin row of 0x00993B50 and has no object of its own in the link; the same tries, with the same result.
- Cures tried for 0x009971A0 0x00485420: this row is a thin row of 0x00993B50 and has no object of its own in the link; the same tries, with the same result.
- Cures tried for 0x009971E0 0x00485420: this row is a thin row of 0x00993B50 and has no object of its own in the link; the same tries, with the same result.
- Cures tried for 0x00997240 0x00485420: this row is a thin row of 0x00993B50 and has no object of its own in the link; the same tries, with the same result.
- Cures tried for 0x009973C0 0x00485420: this row is a thin row of 0x00993B50 and has no object of its own in the link; the same tries, with the same result.
