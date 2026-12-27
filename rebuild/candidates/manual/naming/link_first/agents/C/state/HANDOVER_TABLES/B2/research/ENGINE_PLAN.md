# Engine tables: research plan (D2, 2026-12-27, measured at b6eed413d8)

Files here: `ENGINE_TABLES.tsv` (54 lines: the 53 of the list and 0129DC5C, found beside them), `SLOTS.tsv` (every slot in Fable.exe with address, landed name and PDBs), `MEASURE.txt` (which row writes which table how).
**How measured.** 211 landed rows that write one of the tables were compiled from the HEAD tree and read with `vtgate2.py`. Table names come from the type records in Fable.exe (RTTI) and stand in the PDBs, except `CASoundManager` and `CActiveSoundInfo` (no PDB has that sound module).

**Result.** The 53 lines are 52 table addresses. All are wrong at HEAD. C_BANKFILE_1 closes nine lines and five of the seven rows of 0129C82C. For almost every other table the shared header already has the whole class, or another landed row holds an equal copy.

## Causes
| No | Cause | Lines | Cure | Proved on |
|---|---|---|---|---|
| 1 | Local class with only one or two of the virtual functions | 45 | the shared header of the class; where it lacks a constructor, one line behind a switch | 0x00A47110: equal, 20 of 20 slots; 0x00A0D810: equal |
| 2 | Row of a deleting destructor or small constructor with a minimal class | 12 | thin row of a landed row that already has it | equal copies measured for 11 rows |
| 3 | The deleting destructor has the destructor expanded, or the constructor is needed for that | 11 | constructor and destructor in one source file | C_BANKFILE_1; 0x00A0D950 equal in a joined trial file |
| 4 | An invented second virtual function, table too long | 6 | the shared header | 0x00AAB810: equal, table right |
| 5 | Invented class (`_Retail`, `CSB_Derived`, `BankState`, `CLoadedMesh`) | 8 | the class that the table's type record names | 0x00A22330 is `CSBCCorridor`: equal, four tables right |
| 6 | Overrides in another order than the base class | 1 | order of the base class's header | 0x00A4EEC0: equal, 7 of 7 slots |
| 7 | The landed row of a slot has a made-up name | 14 | the PDB name, callers with it | 0x00A66F80: 17 of 18 slots right, the last lacks only the name |
| 8 | The header does not have the class at all | in kits 1, 2, 4 | the class behind a switch that is off by default | C_BANKFILE_1 |

A line can have more than one cause.

## Kits, in this order
| Kit | Rows about | Tables | Depends on |
|---|---|---|---|
| 1 C_BANKFILE_1 | 50 | 9 lines, 0129C82C in part | built, before the gate |
| 1b C_LEVELWAD_1 | 2 | none; the call of 0x00502170 goes to the real 0x00501D30 | C_BANKFILE_1 landed |
| 2 C_GRAPHBANK_1: graphic and mesh banks, textures, lip sync | 24 | 0129C8CC C888 C878 CE94 CE7C DC50 DC24 DC5C D3A4, rest of C82C | C_BANKFILE_1 landed |
| 3 C_INPUTCON_1: input and console | 13 | 0129CA10 CA38 D620 DBC4 C3E4 C4E0, 0122E5C8 E638 | none |
| 4 C_FILEFONT_1: files, fonts, video | 20 | 0122ECCC 012724D4 0129CF8C AB38 EAD4 C998 A7CC B3BC | C_BANKFILE_1 for the font banks |
| 5 C_ANIMPHYS_1: animation, mesh files, physics | 22 | 0129D498 D534 D548 B860 E144 E194 EFBC EFC8 F048 DC68 DE70 DEA4 | none |
| 6 C_NAVSOUND_1: navigation and sound | 9 | 0129D4A4 CC1C DEBC A574 E674 B928 | none |

Kits 3, 5 and 6 do not touch a file of the others. They can be built while kit 2 waits.

## Questions
1. **Slot homes with a new name** (cause 7, 20 rows). For 0x00AAC7D0 and 0x00A55400 no PDB has the spelling, for the others all three have it. Callers and bindings go with each name. Is one claim per kit enough?
2. **0x00A55400** is the compiler's thunk to `C3DAnimation2`'s deleting destructor. The PDBs have it with other offsets (their class is larger), so the exact spelling `??_EC3DAnimation2@@WCM@AEPAXI@Z` stands in none. May it land with a descriptive line?
3. **0x009ED190** (`CConsole::Initialise`, 322 lines) writes three of the tables alone. If it does not match on the shared headers in two attempts, the lines 0122E5C8, 0122E638 and 0129C4E0 stay open.

## Not known
- 0x00A0D290: table right on the header, own function not equal yet (order of three stores). 0x00A0D4A0: needs the list's and `CProcessedInput`'s inline constructors. 0x00A87140: needs the array member of the header's second switch.
- Not tried: 0x009BDB00, 0x00A6DA40, 0x00AC56F0, 0x00A5FFD0, 0x009D88D0, 0x00A86CD0, 0x00AA4710, 0x00A39B40 and its three neighbours.
- A row that is not on the list and writes one of the tables wrong stands in column 7; only rows that share a class with the list were compiled, so there may be more.
