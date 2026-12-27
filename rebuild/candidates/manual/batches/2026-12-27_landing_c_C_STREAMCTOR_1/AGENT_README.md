# C_STREAMCTOR_1: the three constructors of CMemoryDataInputStream in the source file of the data streams, 34 rows

Account C link-first kit, follow-up of C_STREAMTAB_1. Built from the draft with the same stage files (sha 942da7a19a); the line of the copy below stands in rebuild/oracles/slot_copy.tsv, written by the coordinator. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

**Three constructors.** 0x00994930 `(const void*, unsigned long)`, 0x00995EE0 `(const CMemoryDataOutputStream&)` and 0x00995F50 `(const CCharString&)` are written in the file of 0x00993B50, lib_data_stream.cpp, where both PDBs have them. Their own files become thin rows of that file. The names of the functions do not change. 0x00995F50 names the empty text at 0x0129AAF4 `CCharString::NullChar`, the name of that address in the bindings; the made-up `g_emptyLiteral_0129aaf4` had this one user and goes (TABLE_CHANGES.tsv). Before, each file had local copies of the class and of its bases, and its class table 0x0123675C had one slot of eleven, a made-up `v00`.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x0123675C | `CMemoryDataInputStream` | 11 | 1 (three constructors), - (others) | 0 | 11 | 0, the copy below | 34 rows |

The nine other class tables of the file are as at HEAD: right, with all slots.

**Shared header.** engine/CMemoryDataInputStream.h gets the switch `FABLE_RETAIL_CMEMORYDATAINPUTSTREAM_OPENSTRINGSOURCE`, off by default: the declaration of `OpenStringSource(const CCharString&)`, which both PDBs have. It is expanded in 0x00995F50 and Fable.exe has no copy of it. The file of 0x00993B50 sets it, and two switches that the header already has (`_CHARSTRING`, `FABLE_RETAIL_WAD_ADD_FILE_PASS24`) for the other two constructors.

**30 rows join without a change of their own.** They are the landed thin rows of 0x00993B50. Their objects hold what the file holds, so the copy below is in them too, and each has its own line.

**The copy that differs (open work, not accepted as right).** The three constructors store the class table 0x0123675C, so the object has to hold the deleting destructor of the class, slot 0. The compiler writes it with 36 bytes, with `~CDataStream` expanded, because the body of 0x00993B10 stands in the same file. The home 0x00485420 has 30 bytes and calls it.
- Slot 0 of 0x0123675C is the only wrong line in all tables of the object (`logs/vt_00993b50.expected`).
- The link keeps the home: in rebuild/oracles/link_order.txt 0x00485420 is line 3703 and 0x00993B50 is line 31944 (head 7cae5108d7). The pair to keep in this order is 0x00485420 before 0x00993B50.
- Both do the same: `logs/control/CMemoryDataInputStream_G.emu_valid.txt`, 60 runs with the flags 0 to 3 and 31 states of the stream, all blocks of home and copy run (3 of 3 each), 4 of 4 planted mistakes found in each. Run again on this file with `logs/control/emu_stream.py`.
- Owner, 2026-12-26: "Allow both if retail supports them"; EXTRA_RULES, section "a differing copy in a slot of a class table", has the count in Fable.exe.
- One line per row in DIFFCOPY_REF.tsv, DIFFCOPY_OK.txt and VT_ACCEPT.tsv, 34 each; the hash of the copy is the same in all.

**Tests.** Six tests change; all 34 were run with the new text and pass.
- 0x00994930, 0x00995EE0, 0x00995F50: the old tests checked a copy of the constructor that stood in the test. The new ones run the row's own code and read every member of the object after it, with an empty source too for the last two.
- 0x00405FA0, 0x009944A0, 0x009971E0: these link the whole file, which now names three more virtual functions of `CMemoryDataInputStream` and `CCharString::NullChar`; they get stand-ins for them. Their checks are unchanged.

## 2. Checks

On the objects of the kit build (head 8f2ac8b16a). None of the 11 replaced files has changed up to bb724248e1. The pre-check stopped in steps 5 and 6 at the 34 recorded copies and nowhere else (logs/precheck.log, logs/refok.txt). The full gate passed with all steps at bb724248e1 (logs/land_check.log); its step 5 accepted the 34 copies and refused none. logs/trial/ holds the output of the draft's trials, from before the line in slot_copy.tsv.
- Own bytes: 34 rows equal Fable.exe with the same relocation places, 48, 110 and 85 bytes for the three constructors. 34 tests of 34 pass.
- Called addresses (step 4c): 125 references, 0 wrong. Three, in text that the kit does not change, name the target otherwise than the landed row of the target does: `CCompressorZlib::SetStreamInput(const void*, ...)` 0x00A3AB90 in 0x00996990 and 0x00996A40, `CDataInputStream::CopyTo` 0x009964E0 in 0x00996BE0. Both PDBs have the spelling of the kit's rows; the names of the two targets are work for a name kit. Data (4d): 0 rows differ.
- Step 5 asks `harmless_copy.py check` about the copy in each of the 34 objects: 34 times allowed, at head 7cae5108d7.
- Step 6: in all 34 objects slot 0 of 0x0123675C is the only wrong line, and every result is the recorded one (logs/vt_*.expected).
- Step 6b: 34 row objects, 0 clashes, 0 outside copies listed. Step 7b: 34 objects linked, 0 LNK2005 symbols or definers gained. Step 7d: no home changes.
- Copies in the four rows with own text or a new parent: 40 used and 108 unused equal, 4 differ, the copy above, one in each object.
- engine/CMemoryDataInputStream.h is read by 1,042 landed rows; the preprocessed text of every one outside the kit is unchanged.
- callkit.py names one group to look at: 0x00A24520, 0x00B420F0, 0x00B6DC40, 0x00BDE390 and 0x00BF8030 call 0x00994930 and have no entry in its census. Their objects call it by the name it has here, so nothing is open.
- Lengths: the comments of 0x00995EE0 and 0x00995F50 give the length of the code, 110 and 85 bytes; the catalog's 112 and 96 include the filler up to the next function.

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

## Landing

- Queue subject: land: the three memory stream constructors stand in the data stream file and write the whole class table, 34 rows
- Body: 0x00994930, 0x00995EE0 and 0x00995F50 become thin rows of 0x00993B50, and class table 0x0123675C has all 11 slots. Each object keeps one pick-any copy of the deleting destructor that differs from its home 0x00485420 (open work, owner's word of 2026-12-26).
- This kit touches neither link_order.txt, link_order_first.tsv nor slot_copy.tsv. 0x00994930, 0x00995EE0 and 0x00995F50 still have a line in link_order.txt (31986, 32010, 32011 at 7cae5108d7); a thin row has none, so the three lines can go when the kit lands. All other thin rows of the kit have no line any more.
