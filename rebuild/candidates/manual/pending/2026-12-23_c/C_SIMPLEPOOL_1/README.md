# C_SIMPLEPOOL_1: CSimpleMemoryPool stands in one file, as in retail, 18 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

18 rows. 2 functions take another name; the others keep theirs and only call by better names. Shared headers: 1 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_SIMPLEPOOL_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00A5C790 | `void CSimpleMemoryPool_Methods::Reset(void)` | `void CSimpleMemoryPool::Reset(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00A5C850 | `unsigned long CSimpleMemoryPool_Methods::CalculateMemoryAllocatedByClient(void)` | `unsigned long CSimpleMemoryPool::CalculateMemoryAllocatedByClient(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x0129D568 | `const CSimpleMemoryPool::CMemoryBlock::`vftable'` | 0x00A5C7E0, 0x00A5C890 |

**Not a plain rename.** The pool's functions stand one after the other at 0x00A5C570 to 0x00A5C9B0, from one source file. We had thirteen files, eleven of them with private copies of the pool, its area or its block. Four class tables were wrong (0x00A5C670, 0x00A5C7E0, 0x00A5C890, 0x00A5C9B0), two functions had the made-up class CSimpleMemoryPool_Methods, and four rows carried a forced helper DeleteBlocks that no PDB knows. The file of 0x00A5C570 is the unit now, with all functions in the order of Fable.exe on the shared header; twelve rows only include it. A call through a missing slot would read the bytes behind the table. The kit has 18 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x012354D0 | `CIVCountedPointeeBase` | 2 | 1, 2 | 0, 2 | 2 | 0 | 13 rows |
| 0x0129A064 | `CSimpleMemoryPool` | 1 | 1 | 1 | 1 | 0 | 13 rows |
| 0x0129D568 | `CSimpleMemoryPool::CMemoryBlock` | 2 | 2, 3 | 0, 2, 3 | 2 | 0 | 13 rows |

**Renamed homes.** 2 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x00A5C790 | `?Reset@CSimpleMemoryPool_Methods@@QAEXXZ` | `?Reset@CSimpleMemoryPool@@QAEXXZ` |
| 0x00A5C850 | `?CalculateMemoryAllocatedByClient@CSimpleMemoryPool_Methods@@QAEKXZ` | `?CalculateMemoryAllocatedByClient@CSimpleMemoryPool@@QBEKXZ` |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x00A5C570 | CArea CSimpleMemoryPool | none |
| 0x00A5C600 | CArea CMemoryBlock CSimpleMemoryPool | none |
| 0x00A5C670 | CIVCountedPointeeBase CMemoryAllocator CMemoryBlock | none |
| 0x00A5C6E0 | CIVCountedPointeeBase CMemoryAllocator CMemoryBlock | none |
| 0x00A5C720 | CArea CIVCountedPointeeBase CMemoryBlock CSimpleMemoryPool | none |
| 0x00A5C790 | CArea CMemoryBlock CSimpleMemoryPool_Methods | none |
| 0x00A5C7E0 | CArea CIVCountedPointeeBase CMemoryBlock CSimpleMemoryPool | none |
| 0x00A5C850 | CArea CMemoryBlock CSimpleMemoryPool_Methods | none |
| 0x00A5C890 | CArea CIVCountedPointeeBase CMemoryAllocator CMemoryBlock CSimpleMemoryPool | none |
| 0x00A5C910 | CArea CIVCountedPointeeBase CMemoryBlock CSimpleMemoryPool | none |
| 0x00A5C9B0 | CIVCountedPointeeBase CMemoryAllocator CMemoryBlock | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CSimpleMemoryPool.h | FABLE_RETAIL_CSIMPLEMEMORYPOOL_COMPLETE | the two constructors of CMemoryBlock, `Free` and the private helpers | 0x00A5C570 |

**The text follows FableWin.** Ego_r.pdb and FableWin.pdb have the private helpers CreateArea and InsertFreeArea. Align, GetHeaderSize and CArea::GetDataPointer stand in FableWin.pdb alone (one PDB). FableWin's debug code shows what each of them does (0x032F3C90, 0x032F3FA0, 0x032F4BE0, 0x032F4C20, 0x032F3F80): CreateArea takes off the header size itself. ClearMemoryBlocks reads FirstMemoryBlock again and tests at the head of a while loop (0x032F4970). With that text the compiler expands it in FreeAll by itself, as retail did, and the forced helper is not needed: with the older text FreeAll has 54 bytes and calls ClearMemoryBlocks, with FableWin's it has retail's 101.

**Two names.** 0x00A5C790 is `CSimpleMemoryPool::Reset` and 0x00A5C850 is `CSimpleMemoryPool::CalculateMemoryAllocatedByClient() const`; both stood in the made-up class CSimpleMemoryPool_Methods, the second one not const.

**Two casts.** `CArea::GetDataPointer` and `Free` step over the 16-byte header by address, as FableWin does; each has one reinterpret_cast. The rows had more of them before.

**0x00A25970, ~C3DAnimationInfo, is in the kit for its test only.** Its code does not change. Its behaviour test includes the file of 0x00A5C5E0 and defined four pool functions of its own beside it. That file holds the whole pool now, so the test takes the pool's functions from there and builds its two blocks with the real constructor. It checks the same 128 cases as before. Four more landed tests (0x00A25B20, 0x00A265B0, 0x00A26290, 0x00A4C1C0) and the test of 0x00A5C5E0 only include this one.

**What the count in section 4 means.** Call sites (`callkit.py`), two groups to look at, both without an entry in the census: the constructor 0x00A5C570 is called by 0x00BB5040, and `ClearMemoryBlocks` 0x00A5C600 by 0x00987F10, 0x0098ABF0 and 0x00BB6730. The four callers are outside the kit. The two functions keep the names they have at HEAD, so nothing changes for the callers.

**Rows whose test changes with 0x00A25970.** The tests of 0x00A25B20, 0x00A26290, 0x00A265B0 and 0x00A4C1C0 include the test of 0x00A25970, which the kit changes, so the gate wants the four rows in the kit. The code of the four does not change. 0x00A25B20, 0x00A26290 and 0x00A265B0 had only a `// Leaf:` line and get the usual head lines (what the function does, address, size, source of the name).

**Selection of 0x00A5C5C0, SetCapacity.** At HEAD the row defined the function `inline` and used it once from a scaffolding function, because the row of the constructor 0x00A5C570 carried an inline definition of its own. Now SetCapacity is written once, outside the class, in the file of 0x00A5C570, and is a strong definition there; the scaffolding is gone. The constructor stands in the same file and has the body expanded, as in Fable.exe. No other row emits a copy: step 6b finds 0 clashes.

**Tests.** One test changes, that of 0x00A25970 (above). Every row's test was run with the new text and passes.

**Comments.** The head comments of the twelve rows that include the unit name the function and the unit; notes on the private copies went together with them.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00A5C570, 0x00A5C670, 0x00A5C7E0, 0x00A5C890, 0x00A5C9B0.
- Slot names against the homes: all 73 slots of the 5 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `?_M_increment@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z` (home 0x004292C0) in 0x00A25970, 0x00A25B20

## 3. Open work

Two functions of the unit have no landed row yet: `CMemoryBlock(unsigned char*, unsigned long)` at 0x00A5C6B0 (40 bytes) and `Free` at 0x00A5C700 (30 bytes). The unit holds them because the file of Fable.exe has them there, and their code equals Fable.exe. They can get rows of their own in a later kit.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 18.
- Behaviour tests (`logs/kit_tests.log`): 18 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 18 rows pass, 0 stop.
- Call targets (step 4c): C_SIMPLEPOOL_1: 27 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_SIMPLEPOOL_1: 18 rows read, 0 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 18 row objects, 0 clashes; 5 new self names, 0 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_SIMPLEPOOL_1 renamed homes 5 call sites 27 groups to look at 2
- Local classes (`local_models.py`): 16 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 69 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 1 homes, 0x00A5C5C0, go from pick-any to strong: 1 with the reason in TO_STRONG.tsv (0x00A5C5C0).
- Full gate, all steps, on this stage: GATES_PASS on cd6900a069 (`logs/land_check.log`).

## Landing

- Queue subject: land: CSimpleMemoryPool's functions share one unit, 18 rows
- Body: Retail compiled them in one file. The file of 0x00A5C570 holds them on the shared header now, with the private helpers of the PDBs (three of the five stand in FableWin.pdb alone), and twelve rows include it. Four wrong class tables are right, Reset and CalculateMemoryAllocatedByClient have their real names, and a forced helper is gone.
