# C_BANK_CLASS_2: the old name of the sound bank goes, and libpk/CScriptHost.h with it

Account C link-first kit, 521 rows: 66 edited, 283 joining rows with code, 172 joining unwind rows. It follows C_BANK_CLASS_1 directly and finishes it. No name, no byte, no class table and no compiler flag changes.

## Why

C_BANK_CLASS_1 gave the bank of the audio library its one class, `CStreamSoundBank`. To keep that kit small, five headers chose between the new and the old name (`CScriptHost`) by a switch, with a typedef. This kit takes the choice away.

## What changes

| header | change |
|---|---|
| libpk/CScriptHost.h | removed; no file includes it any more |
| libpk/CCustomDriver.h, CDriverGroup.h, CSoundSystemVisitors.h, PKCCustomDrivers.h | `class CStreamSoundBank;` without switch and typedef; members and parameters name that class |
| libpk/CBankProcessor.h | always includes libpk/CStreamSoundBank.h; `m_pManager` is a `CStreamSoundBank*` |
| libpk/CStreamSoundBank.h | comments only. FABLE_RETAIL_BANK_CLASS stays, as an ordinary opt-in for the class and its lists, off by default |
| libpk/CLoadLog.h | comment only |

- One comment in libpk/CDriverGroup.h gave a wrong address for the bank's constructor, 0x00C0EBC0, which is no function. It is 0x00C0EDF0.
- The edited rows change in their comments, in the include (libpk/CStreamSoundBank.h or libpk/CLoadLog.h for libpk/CScriptHost.h), in the switch and in the static assertions on the bank's members. Their code is the same.
- The notes in descriptive_names.tsv that still had the old name have new text (DESCRIPTIVE.tsv, 22 lines). The symbols and the basis in these lines stay.
- Two tests change, because they used the old class: those of 0x00C097F0 and 0x01213C1A. They check the same as before.
- **Older wrong comments, corrected here** (account A's yes of 2026-12-27; they were wrong before C_BANK_CLASS_1 and no code changes with them):
  - 0x00C1E260: the first line named `CAIStateGroupBase::PeekThingSearchTools`; the row is `CDriver::~CDriver`.
  - 0x00C0EAD0: the first line named `CTCMapwho::OnDie`; the row is `CStreamSoundBank::DeleteDriver`.
  - 0x00C1D810 (`CStreamedSample::GetReadLength`) and 0x00C1EB10 (`CSample::~CSample`): the first line was empty.
  - 0x00C097F0: the line on the compiler flags named /EHsc; the catalog has no such flag for the row. 0x01212148: the line with the parent's symbol had the name that C_PKTABLES_4 replaced; it is `PKCEventTriggers::GetRange`. The kit builder compares both lines and stops when they are wrong.
  - Each of the first four now says what the function does, its size and what it calls, read in Fable.exe.
  - The tests of 0x00C0EB40 and 0x00C0EC90 ran a copy of the function on classes of their own (`CWatcher`, `CScriptOwnerThing`). They run the row's own code on the shared classes now, with the same cases: an empty list and three groups; the flag off, then on with three of five samples without a reference. The order of the deletions is checked too.

- **Nine unwind rows whose parent is edited here** are rows of the kit, so that they get its full checks. Only their comments change:
  - 0x012111C0, 0x01211200, 0x01211240 and 0x01213FD0: the first line gave the parent a placeholder name (`unattributed_Call...`); it is `PKCTRList<T>::ForEach` for `CDriver`, `CDeferredTrigger`, `CDriverGroup` and `CLoadMessage`.
  - 0x01213F90: the first line named `CGameScriptInterface_EntitySetAsOpinionSource`; the parent is `CLoadLog::SetSourceName`.
  - These five and 0x01213C05 now say which object the code destroys, read in Fable.exe.
  - 0x012117A5, 0x012117AD, 0x01213BF0 and 0x01213C05 had no line with the parent's symbol (`// Leaf:`); they have one now.

- 0x012117C2, 0x012117A5 and 0x012117AD had no line with the compiler flags. The kit builder adds it (`// Flags: /O2 /Oy /W3 /EHsc`), so that the file names the flags its unit is compiled with. In 0x012117C2 it is the only change.

**What is left of the old name.** Nothing in the texts under rebuild/src, rebuild/include, rebuild/tests and rebuild/oracles, the 29 rows below included: 121393 files were read, the tables as they are after the landing. The word stands only as part of a file name, in 11 include lines and in the paths of 12 rows in the catalog (logs/control/oldname.txt). Files are not renamed for a name.

## The rows

**Headers counted before the build.** Row files with an include line for them, before and after the kit: libpk/CBankProcessor.h 45 and 45, libpk/CLoadLog.h 2 and 4, libpk/CScriptHost.h 15 and 0. Every landed row that reads one of the changed headers, directly or through another file, was preprocessed with the headers before and after; a row whose text differs is in the kit.

**Edited, 66** (the nine unwind rows with new comments and 0x012117C2 among them):

0x00C097F0 0x00C0A1B0 0x00C0E600 0x00C0E6B0 0x00C0E700 0x00C0E870 0x00C0E970 0x00C0E9E0 0x00C0EA10 0x00C0EAD0
0x00C0EB40 0x00C0EC90 0x00C0EEF0 0x00C0F110 0x00C0F120 0x00C0F130 0x00C0F140 0x00C0F150 0x00C0F6E0 0x00C0F8E0
0x00C0FAE0 0x00C12E50 0x00C16CE0 0x00C16D90 0x00C16E10 0x00C16F00 0x00C17400 0x00C174A0 0x00C17640 0x00C1D7F0
0x00C1D810 0x00C1D9A0 0x00C1E080 0x00C1E090 0x00C1E0C0 0x00C1E0D0 0x00C1E0E0 0x00C1E260 0x00C1EA20 0x00C1EA50
0x00C1EA80 0x00C1EB10 0x00C1EB30 0x00C1EBF0 0x00C2E0C0 0x00C2E140 0x00C2E4D0 0x00C2E610 0x00C2E7A0 0x00C2EB00
0x00C308A0 0x00C30BE0 0x00C3AB50 0x00C3B0E0 0x012111C0 0x01211200 0x01211240 0x012117A5 0x012117AD 0x012117C2
0x01212148 0x01213BF0 0x01213C05 0x01213C1A 0x01213F90 0x01213FD0

**Joining rows with code, 283.** The text of an included header changes for the row or for its test; the row's own code does not:

0x00C088C0 0x00C088D0 0x00C08940 0x00C089F0 0x00C08A00 0x00C08B70 0x00C08B80 0x00C08C50 0x00C08D40 0x00C09110
0x00C091A0 0x00C09270 0x00C092D0 0x00C09380 0x00C094A0 0x00C09860 0x00C098F0 0x00C09920 0x00C099F0 0x00C09AD0
0x00C09B10 0x00C09B20 0x00C09B40 0x00C09DB0 0x00C0A160 0x00C0A220 0x00C0A240 0x00C0A250 0x00C0A300 0x00C0A470
0x00C0A530 0x00C0A550 0x00C0A560 0x00C0A570 0x00C0A580 0x00C0A590 0x00C0A5A0 0x00C0A5B0 0x00C0A660 0x00C0AB60
0x00C0AF20 0x00C0B380 0x00C0E580 0x00C0E590 0x00C0E5C0 0x00C0E5E0 0x00C0E6E0 0x00C0E770 0x00C0E7E0 0x00C0E8E0
0x00C0E950 0x00C0E980 0x00C0EA70 0x00C0EAF0 0x00C0EB20 0x00C0EB70 0x00C0EC10 0x00C0EC60 0x00C0ECE0 0x00C0EDF0
0x00C0EF10 0x00C0EFE0 0x00C0F000 0x00C0F010 0x00C0F040 0x00C0F050 0x00C0F060 0x00C0F4B0 0x00C0F4D0 0x00C0F580
0x00C0F5D0 0x00C0F640 0x00C0F660 0x00C0F680 0x00C0F6A0 0x00C0F6C0 0x00C0F780 0x00C0F7D0 0x00C0F840 0x00C0F860
0x00C0F880 0x00C0F8A0 0x00C0F8C0 0x00C0F980 0x00C0F9D0 0x00C0FA40 0x00C0FA60 0x00C0FA80 0x00C0FAA0 0x00C0FAC0
0x00C0FB80 0x00C0FBA0 0x00C0FBC0 0x00C0FC00 0x00C0FC70 0x00C0FC90 0x00C0FCB0 0x00C0FCD0 0x00C0FCF0 0x00C0FD10
0x00C0FD50 0x00C0FD90 0x00C0FDD0 0x00C0FDF0 0x00C0FE40 0x00C0FE90 0x00C0FEE0 0x00C0FF30 0x00C0FF80 0x00C0FFA0
0x00C11180 0x00C111C0 0x00C12140 0x00C12CD0 0x00C12D50 0x00C13140 0x00C131C0 0x00C13310 0x00C133D0 0x00C135E0
0x00C14C30 0x00C155D0 0x00C155F0 0x00C15620 0x00C15640 0x00C15A70 0x00C15C00 0x00C15C70 0x00C16050 0x00C16310
0x00C164B0 0x00C16580 0x00C165A0 0x00C17260 0x00C172F0 0x00C17800 0x00C17820 0x00C19680 0x00C196A0 0x00C199A0
0x00C19AD0 0x00C1C110 0x00C1D7D0 0x00C1D820 0x00C1D850 0x00C1D880 0x00C1D8B0 0x00C1D8C0 0x00C1D930 0x00C1D940
0x00C1D950 0x00C1D9B0 0x00C1DD30 0x00C1E050 0x00C1E0F0 0x00C1E110 0x00C1E180 0x00C1E1E0 0x00C1E1F0 0x00C1E200
0x00C1E210 0x00C1E220 0x00C1E230 0x00C1E280 0x00C1E300 0x00C1E4D0 0x00C1E500 0x00C1E570 0x00C1E5A0 0x00C1E6D0
0x00C1E750 0x00C1E780 0x00C1E7D0 0x00C1E800 0x00C1E850 0x00C1E9C0 0x00C1E9F0 0x00C1EA40 0x00C1EAA0 0x00C1EC40
0x00C1EEE0 0x00C1F4E0 0x00C21F00 0x00C25C60 0x00C25CE0 0x00C25D50 0x00C26060 0x00C262A0 0x00C262E0 0x00C26390
0x00C26400 0x00C26DE0 0x00C29EC0 0x00C29F70 0x00C2C7E0 0x00C2CAD0 0x00C2DA00 0x00C2E0A0 0x00C2E190 0x00C2E2B0
0x00C2E5A0 0x00C2E8D0 0x00C2E960 0x00C2EBA0 0x00C2ECD0 0x00C2ED20 0x00C2ED90 0x00C2EDC0 0x00C2EDF0 0x00C2EE80
0x00C2EF90 0x00C2EFC0 0x00C2EFF0 0x00C2F030 0x00C2F070 0x00C2F150 0x00C2F190 0x00C2F270 0x00C2F2B0 0x00C2F3B0
0x00C2F3E0 0x00C2F410 0x00C2F7D0 0x00C2F970 0x00C2FA20 0x00C2FBC0 0x00C2FC70 0x00C2FE10 0x00C2FEE0 0x00C2FF50
0x00C2FF70 0x00C2FF90 0x00C2FFB0 0x00C2FFD0 0x00C2FFF0 0x00C30030 0x00C300A0 0x00C300C0 0x00C300E0 0x00C30100
0x00C30120 0x00C30140 0x00C30180 0x00C301F0 0x00C30210 0x00C30230 0x00C30250 0x00C30270 0x00C30290 0x00C302B0
0x00C30300 0x00C30350 0x00C303A0 0x00C303C0 0x00C303E0 0x00C30400 0x00C30450 0x00C304A0 0x00C304F0 0x00C30550
0x00C305E0 0x00C30640 0x00C306D0 0x00C30730 0x00C30E90 0x00C30F60 0x00C34410 0x00C3B0C0 0x00C3B690 0x00C3B6B0
0x00C3B710 0x00C3B7A0 0x00C3B840 0x00C3B850 0x00C3B930 0x00C3B960 0x00C3B970 0x00C3BAF0 0x00C3BB50 0x00C3BCB0
0x00C44EB0 0x00C61CA0 0x00C62400

**Joining unwind rows, 172.** They include the file of their parent:

0x01210A00 0x01210A12 0x01210A24 0x01210A5A 0x01210A62 0x01210A77 0x01210A7F 0x01210A94 0x01210A9F 0x01210AAD
0x01210AB8 0x01210AC3 0x01210ACE 0x01210AF0 0x01210B1C 0x01210B24 0x01210B36 0x01210B5A 0x01210B6C 0x01210B7E
0x01210B86 0x01210B91 0x01210B9C 0x01210BAE 0x01210BB6 0x01210BBE 0x01210BC9 0x01210BD4 0x01210BDC 0x01210BE7
0x01210BF2 0x01210BFD 0x01210C08 0x01210C13 0x01210C40 0x01210C60 0x01210CE0 0x01210DA0 0x01210E3E 0x01210F03
0x01210FE0 0x01210FF2 0x01211007 0x0121101C 0x01211031 0x01211046 0x0121105B 0x0121106D 0x0121107F 0x01211091
0x01211099 0x012110A4 0x012110AF 0x012110BA 0x012110C5 0x012110D0 0x012110DB 0x012110E3 0x012110EB 0x012110F3
0x01211105 0x0121110D 0x01211118 0x01211123 0x0121112B 0x01211136 0x0121113E 0x01211149 0x01211151 0x0121115C
0x01211164 0x012111A0 0x012111E0 0x01211220 0x01211260 0x01211280 0x012112A0 0x012112C0 0x012112E0 0x012116A1
0x01211781 0x01211793 0x012117D4 0x012117E6 0x012117F8 0x01211C06 0x01211C18 0x01211C72 0x01211C7A 0x01211CC0
0x01211CD2 0x01211CE4 0x01211DAC 0x01211DC1 0x01211DD3 0x01211DE8 0x01211DF3 0x01211DFE 0x01211E13 0x01211E25
0x01211E30 0x01211E45 0x01211E57 0x01211E62 0x01211E6D 0x01211E82 0x01212100 0x0121215A 0x01212460 0x012125D0
0x012125E2 0x01212600 0x01212612 0x01212624 0x01212640 0x0121264B 0x01212660 0x0121266B 0x01212915 0x0121291D
0x01212928 0x01213320 0x01213952 0x0121395A 0x012139B7 0x01213C2C 0x01213C3E 0x01213C46 0x01213C80 0x01213CA0
0x01213CC0 0x01213CE0 0x01213CEB 0x01213CF3 0x01213D30 0x01213D3B 0x01213D43 0x01213D80 0x01213D8B 0x01213D93
0x01213DD0 0x01213DF0 0x01213E10 0x01213E30 0x01213E50 0x01213E70 0x01213E90 0x01213E98 0x01213EB0 0x01213EB8
0x01213ED0 0x01213ED8 0x01213EF0 0x01213EF8 0x01213F10 0x01213F18 0x01213F30 0x01213F38 0x01214030 0x01214049
0x0121406C 0x01214077 0x01214E30 0x01214E42 0x01214E4A 0x01214E60 0x01214E75 0x01215369 0x01215374 0x0121537F
0x01215387 0x01215392

**Two unwind rows stay out:** 0x01210D00 and 0x01210D20. Their parents 0x00C0A250 and 0x00C0A300 join only because the text of their tests changes; the text that the two unwind rows read is the same before and after. The checks of the kit compile both again.

## The objects are the same

550 rows were compiled: the 521 of the kit and the 29 below, each at one path from the tree of the gate (FullDecomp-C 539c061581, with C_BANK_CLASS_1 as landed) without the kit and with it. Compared were the bytes of every section, the relocations and the symbol names. 550 objects: 315 are equal, 235 are equal when two marks of the compiler are left out, 0 are different. The two marks are the number that the compiler makes for an unnamed namespace (`?A0x...`) and the symbol numbers in `.sxdata` (their handlers were compared by name). The log is logs/control/objects.txt, one line per row, with the programs beside it.

**29 rows that are compared but not in the kit.** They are `CSoundEvent` and its neighbours:

0x00C20720 0x00C20750 0x00C207A0 0x00C207C0 0x00C207F0 0x00C20810 0x00C20BE0 0x00C20CB0 0x00C20DF0 0x00C20EE0
0x00C20EF0 0x00C20F20 0x00C20F40 0x00C20F60 0x00C20FD0 0x00C20FE0 0x00C20FF0 0x00C21000 0x00C21010 0x00C212F0
0x00C21310 0x00C21330 0x00C21360 0x00C21620 0x00C216D0 0x00C21700 0x00C21750 0x00C21A20 0x00C21A50

They include the file of 0x00C213C0, which does not change. They stood in the first list only because an assertion in that file writes the path of the file into the text, and the two trees had different paths. Read at one and the same path, their preprocessed texts are the same before and after, for the row files and for the tests: 58 texts, 58 the same (logs/control/text29.txt). Nothing is to be landed for them, and the old name stands in none of them.

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Tables.** 189 objects of the kit hold class tables. Every slot and every length agrees with Fable.exe (vtgate2.py, vtown.py), and slot 0 of each table was read apart (slot0.py).
- **Copies that the rows use.** usedcopies.py: 0 used copies and 0 unused copies differ from their home.
- **Copies outside the kit (step 6b).** 0 clashes, 0 copies that differ.
- **Selection change (step 7d).** No home changes its selection.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** 521 rows have a test and pass it with the text of the kit (kit_tests.log).
- **Rows that include the headers (--headers).** 954 landed rows outside the kit include one of the 7 changed headers. In none of them does the text after the preprocessor change (hdreq.py, the comparison of gate step 4b).
- **Local models.** local_models.py: 63 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** No row changes its status in the tracker. EXPECTED_MOVES.tsv has two lines with the same status before and after (agree_std): 0x012117A5 and 0x012117AD had no name at HEAD and get their first one with the `// Leaf:` line, the symbol of the parent 0x00C12E50.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): 0 names have another signature in a PDB.

**LEFT.tsv.** No line: all 521 rows proved.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C 539c061581; stage sha eb53d2ab147955e969f3ae3e6894bde80d63ff88.

## Landing

- Queue subject: land: the old name of the sound bank goes, 521 rows
- Body: 521 rows, 66 of them edited. The sound bank is CStreamSoundBank everywhere; the header with its old name is removed. No name, byte or class table changes; the objects were compared before and after.
