# C_AMBVISIT_1: the destructor of the ambient volume visitor gets its class and its own class table

Account C link-first kit, 7 rows. Four are edited: 0x00C45070 (the destructor of `CAmbientVolumeVisitor`), 0x00C45080 (its deleting destructor), 0x00C44D80 (its constructor) and 0x00C44DC0 (`CAmbientEmitter::UpdateVolume`, the only function that uses the class). Three join because the shared header changes: 0x00C44BC0, 0x00C377B0 and the unwind row 0x01215345. One compiler flag changes: 0x00C45070 takes /EHsc from the file it includes.

## What was wrong

- 0x00C45070 was landed on a stand-in class `T`, 0x00C45080 on `CLandscapeBackgroundPatch`, a class of the landscape code that has nothing to do with it.
- The object of 0x00C45070 wrote the table 0x012B4150 under the name `??_7T@@6B@`. HEAD has a second name for that address, `??_7CVtable_012b4150@@6B@` (0x00C2AB70), which stays.
- The object of 0x00C44D80, the visitor's constructor, wrote a third class table with one slot, `??_7?$PKCTRItemVisitor@VCUnprovenListItem_012b4190@@@@6B@`. See "The one-slot table".

## What changes

- 0x00C44DC0 defines the destructor in its file. 0x00C45070 becomes a thin row of it.
- 0x00C45080 becomes a thin row of the constructor 0x00C44D80, whose file emits the class table 0x012B7BB4 and with it the deleting destructor. The file of 0x00C44DC0 does not emit it, because nothing there needs that table.
- libpk/CAmbientEvent.h: with the new opt-in FABLE_RETAIL_AMBIENT_VOLUME_DTOR_DECL, off by default, the destructor is only declared. 0x00C44D80 and 0x00C44DC0 set it. The form with `__declspec(noinline)`, which only 0x00C44D80 used, goes.
- libpk/CAmbientEvent.h: the visitor base `CVtable_012b4150` declares its pure `Visit` itself and no longer derives from the template `PKCTRItemVisitor`. The visitor classes beside it, in libpk/CAmbientVisitors.h, have no such base either. The line stands under FABLE_RETAIL_AMBIENT_VOLUME_PASS33, which is off by default; four rows set it: 0x00C44D80, 0x00C44DC0, 0x00C44BC0 and 0x00C377B0.

## The tables

| table | slot 0 | slot 1 | stored at |
|---|---|---|---|
| 0x012B7BB4 `CAmbientVolumeVisitor` | 0x00C44BC0 `Visit` | 0x00C45080 the deleting destructor | 0x00C44D88, the constructor |
| 0x012B4150 `CVtable_012b4150`, the abstract base | 0x00BFEA08 `__purecall` | 0x00C2AB70 its deleting destructor | 0x00C45070 and the rows of the resource visitors |

0x00C45070 stores the table of the base, not its own: the store of the own table is dead before the base's destructor, which is expanded there.

## The one-slot table

A base with only a pure `Visit` would have a table of one slot: `__purecall` 0x00BFEA08, and then no code address. Read in Fable.exe (logs/control/oneslot.txt, with the program beside it):

- The functions of the class store two tables and no other: 0x00C44D80 stores 0x012B7BB4, 0x00C45070 stores 0x012B4150. 0x00C44BC0, 0x00C44DC0 and 0x00C45080 store none. Both tables have two slots.
- In the whole of .rdata 89 words are `__purecall` with no code address behind them. Code holds the address of nine of them: at 0x00418F12, 0x005AB95F, 0x006972A4, 0x00810DB2 and five more places up to 0x0083AD92, 0x0084FCC3, 0x009D8BC4, 0x00A3E324, 0x00B3AFD4 and 0x00B3CB44, 0x00F366AC and 0x00F366E8. None of these places is between 0x00C08000 and 0x00C90000, where the audio library is; the last two are in the fractal code (NFractal).

vtgate2.py on the object of 0x00C44D80:

- At HEAD: GATE2 BAD. For `??_7?$PKCTRItemVisitor@VCUnprovenListItem_012b4190@@@@6B@` it says "retail vftable not found: no type descriptor gives it and no landed binding"; besides, slot 1 of `??_7CAmbientVolumeVisitor@@6B@` is BAD, because 0x00C45080 has the name of another class.
- Now: GATE2 OK. The object holds two tables, 0x012B7BB4 and 0x012B4150, and every slot is OK.

The one-slot table leaves 0x00C44D80 without a line in VT_GONE.tsv, because there is no table it could truly be paired with. Account A agreed to this on 2026-12-26, 20:22 UTC.

So Fable.exe has no table for the template base. That alone does not prove that the source had no such base: a linker drops a table that no code stores. But nothing in Fable.exe shows the base, and the name of the template is ours, so the class is better without it.

## Names

libpk has no PDB and no RTTI, and neither function is in a name list of Ego_r, FableWin or Ego_d. Both names follow from the class, which is descriptive at HEAD already (0x00C44D80), and both have a line in DESCRIPTIVE.tsv. The evidence for the class: 0x00C45080 is slot 1 of the table that the constructor stores; it calls 0x00C45070; and CAmbientEmitter::UpdateVolume 0x00C44DC0 has the visitor as a local, whose unwind code 0x01215345 jumps to 0x00C45070.

The object of 0x00C44DC0 calls `??1CAmbientVolumeVisitor@@UAE@XZ` there at HEAD already, so 0x01215345 keeps its text and its name.

`CVtable_012b4150` is a stand-in with an address in it. It stays in this kit and is on the list for the names.

## Selection

- 0x00C45070 stays strong, as at HEAD. Account A decided it on 2026-12-26, and agreed to 0x00C45080 as a thin row of 0x00C44D80 and to /EHsc for 0x00C45070. What Fable.exe shows does not prove an inline destructor: the unwind code 0x01215345 jumps to the function and the normal path of 0x00C44DC0 has it expanded, but both are in the file that defines it, where the compiler expands a function that is not inline too. The place of the function among template members and small destructors is not used as proof.
- So no other object may hold a copy. At HEAD the objects of 0x00C44D80 and 0x00C44DC0 held pick-any copies from the shared header. Now only 0x00C44DC0 and its thin rows hold the destructor, and it is strong there; 0x00C44D80 refers to it. The two copies that go from pick-any to strong are therefore the ones in the objects of 0x00C44DC0 and 0x01215345; the home of the destructor, 0x00C45070, is strong at HEAD and stays so, and TO_STRONG.tsv has no line.
- 0x00C45080 goes from strong to pick-any. It is a deleting destructor, which VC7.1 always makes pick-any; at HEAD it was strong only because it was landed as an ordinary function of another class.
- The sibling 0x00C450A0, `~CAmbientVoiceGainVisitor`, is pick-any at HEAD and is not touched.

## Proof

- **Bytes.** The four edited functions were compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length (7, 30, 18 and 103 bytes). All are equal, and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** 5 objects of the kit hold class tables. Every slot and every length agrees with Fable.exe (vtgate2.py, vtown.py), and slot 0 of each table was read apart (slot0.py). One table leaves a row for another name and has its line in VT_GONE.tsv: `??_7T@@6B@` of 0x00C45070 is now `??_7CVtable_012b4150@@6B@`, the same address 0x012B4150. One table leaves without a line, because no row emits it now and Fable.exe shows none that it could be paired with: the one-slot table of 0x00C44D80 (section "The one-slot table").
- **Copies that the rows use.** usedcopies.py: 0 used copies and 0 unused copies differ from their home.
- **Copies outside the kit (step 6b).** 0 clashes, 0 copies that differ.
- **Selection change (step 7d).** One home, 0x00C45080, goes from strong to pick-any. It is a deleting destructor. No other home changes.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** 7 rows have a test and pass it with the text of the kit (kit_tests.log). The tests of 0x00C45070 and 0x00C45080 are new: they run the row's own code. The test of 0x00C44DC0 sets the new switch, so that it takes the destructor from the row's object; its checks are the same.
- **Rows that include the header (--headers).** 258 landed rows include the changed header, five of them rows of the kit. In none of the 253 outside the kit does the text after the preprocessor change (hdreq.py, the comparison of gate step 4b).
- **Local models.** local_models.py: 5 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv has 3 addresses that got a name: 2 end as agree_descriptive, 1 end as standin.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): 0 names have another signature in a PDB.

**LEFT.tsv.** No line: all 7 rows proved.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C baf0f9c81c; stage sha 84a1dc41c000dc9d8db9ee335944009cd898f782.

## Landing

- Queue subject: land: the destructor of the ambient volume visitor gets its class and its own class table, 7 rows
- Body: 7 rows, 4 of them edited. The destructor of CAmbientVolumeVisitor is defined in the file of its only user and stays strong; its deleting destructor comes from the file of the constructor. The stand-in name of the base's class table and a one-slot table that no code in Fable.exe stores go away.
