# C_BANK_LISTS_2: the constructors of six abstract lists of the sound bank become rows

Account C link-first kit. Six new rows; no landed row, header, compiler flag or name changes. It follows C_BANK_LISTS_1.

**Problem.** C_BANK_LISTS_1 gave six class tables of libpk their class: the front list `PKCTRList<T>` of the deferred triggers and of the driver groups, and the keyed lists of the buffered samples, the drivers, the deferred triggers and the driver groups. The only instructions that store these tables stand in six functions that had no row. So no landed row bound the tables, and the kit needed 41 records in VT_ACCEPT.tsv.

**New rows**

| Address | Function | Table it stores |
|---|---|---|
| 0x00C0F290 | `PKCTRList<CDeferredTrigger>::PKCTRList(PKCContainer_00c17b70*)` | 0x012B22C8 |
| 0x00C0F3A0 | `PKCTRList<CDriverGroup>::PKCTRList(PKCContainer_00c17b70*)` | 0x012B2308 |
| 0x00C0FBE0 | `PKCTRKeyedList<CBufferedSample, unsigned long, &CBufferedSample::GetPosition>::PKCTRKeyedList(PKCContainer_00c17b70*)` | 0x012B2440 |
| 0x00C0FD30 | `PKCTRMultiKeyedList<CDriver, CSample*, &CDriver::GetSample>::PKCTRMultiKeyedList(PKCContainer_00c17b70*)` | 0x012B2488 |
| 0x00C0FD70 | `PKCTRKeyedList<CDeferredTrigger, unsigned long, &CDeferredTrigger::GetKey>::PKCTRKeyedList(PKCContainer_00c17b70*)` | 0x012B24D0 |
| 0x00C0FDB0 | `PKCTRKeyedList<CDriverGroup, unsigned long, &CDriverGroup::GetNumber>::PKCTRKeyedList(PKCContainer_00c17b70*)` | 0x012B2518 |

Each has 18 bytes, with int3 padding before and after. Each keeps the container it is given (+4) and stores the table of its class. In the four keyed ones the stores of the tables below them are dead and the compiler has dropped them, so the container goes first. The landed 0x00C0F180, the same constructor for the drivers' front list, has the form of the first two.

**Sources.** Explicit instantiations of the constructors that libpk/PKCTRList.h and libpk/PKCTRKeyedList.h already have. The keyed ones include libpk/CStreamSoundBank.h with its opt-in `FABLE_RETAIL_BANK_LISTS` and get `/EHsc`, as the landed rows of the same lists have them. The functions are pick-any: they are members of class templates.

**Nothing calls them.** A search of all code and data of Fable.exe finds no call, no jump and no address of the six. Where a list is built (0x00C0EDF0, 0x00C0FDF0, 0x00C0FE90, 0x00C0FEE0, 0x00C0FF30) the constructor is inline. They are the out-of-line copies that the compiler writes beside the class tables, and retail was linked without removing unused functions.

**Which object they must stand in.** That of the sound bank, the unit whose functions run from 0x00C0ECE0 to 0x00C0FF80: the six stand between functions of the same lists in it (0x00C0F290 between 0x00C0F270 and 0x00C0F2B0, 0x00C0F3A0 between 0x00C0F380 and 0x00C0F3C0, the keyed ones each after a deleting destructor of the run 0x00C0FB80 to 0x00C0FDD0). When the rows of that unit are put into one file, no text of their own is needed for them: the constructor 0x00C0EDF0 makes the compiler write all six.

**Names.** Descriptive: libpk has no PDB or RTTI. Each name follows from the table that the function stores; the classes of the tables are those of C_BANK_LISTS_1. One line each in DESCRIPTIVE.tsv.

**Records.** The kit has no VT_ACCEPT record. VTX

**Copies outside the kit (step 6b).** OUTSIDE

**Tests.** Each test runs the row's own source: it builds the list over a container in memory that holds a known word behind it, checks that the container is kept at +4, that the table is stored, that the word is unchanged, and that a call through the table reaches the container. A second object gets the same table. All pass.

**Names closed.** EXPECTED_MOVES.tsv: MOVES. No name of A's wait list.

**Not checked.** The game was not run.

## Landing

- Queue subject: land: six constructors of the sound bank's lists get rows, so their class tables are bound
- Body: 18 bytes each, called by nothing in Fable.exe; they are the only code that stores the tables 0x012B22C8, 0x012B2308, 0x012B2440, 0x012B2488, 0x012B24D0 and 0x012B2518. New rows on the shared libpk headers, no other file changes.
