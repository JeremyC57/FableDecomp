# C_SIMPLEPOOL_1: CSimpleMemoryPool stands in one file, as in retail

Account C kit (builder CB2), 18 rows, 1 shared header. From plan C5, group OTHER (the class tables of 0x00A5C670, 0x00A5C7E0, 0x00A5C890 and 0x00A5C9B0), and the rest of their source file. Built with `respell_batch.py prep / build` (names in `logs/HAND.tsv`, edits in `logs/edits.patch`). Built at BASEHASH. It needs no other open kit.

## 1. What changes, and why

**Problem.** The pool's functions stand one after the other at 0x00A5C570 to 0x00A5C9B0, from one source file. We had thirteen files, eleven of them with private copies of the pool, its area or its block. Four class tables were wrong, two functions had the made-up class CSimpleMemoryPool_Methods, and four rows carried a forced helper DeleteBlocks that no PDB knows.

**Edit.** The file of 0x00A5C570 is the unit now, with all functions in retail's order on the shared header. Twelve rows only include it (Option S, `OPTION_S.tsv`).

| Row | Function |
|---|---|
| 0x00A5C570 | `CSimpleMemoryPool(unsigned long, unsigned long)`, the unit |
| 0x00A5C5C0 | `SetCapacity` |
| 0x00A5C5E0 | `CalculateMemoryAllocatedByPool` |
| 0x00A5C600 | `ClearMemoryBlocks` |
| 0x00A5C670, 0x00A5C6E0, 0x00A5C9B0 | `CMemoryBlock(unsigned long)`, `~CMemoryBlock`, its deleting destructor |
| 0x00A5C720 | `FreeAll` |
| 0x00A5C790 | `Reset`, was `CSimpleMemoryPool_Methods::Reset` |
| 0x00A5C7E0 | `SetMemoryPool` |
| 0x00A5C850 | `CalculateMemoryAllocatedByClient() const`, was in CSimpleMemoryPool_Methods and not const |
| 0x00A5C890 | `CreateNewMemoryBlock` |
| 0x00A5C910 | `Allocate` |

**The text follows FableWin.** Ego_r and FableWin have the private helpers Align, GetHeaderSize, CreateArea and InsertFreeArea and CArea::GetDataPointer. FableWin's debug code shows what each of them does (0x032F3C90, 0x032F3FA0, 0x032F4BE0, 0x032F4C20, 0x032F3F80): CreateArea takes off the header size itself. ClearMemoryBlocks reads FirstMemoryBlock again and tests at the head of a while loop (0x032F4970). With that text the compiler expands it in FreeAll by itself, as retail did, and the forced helper is not needed: with the older text FreeAll has 54 bytes and calls ClearMemoryBlocks, with FableWin's it has retail's 101.

**Header.** engine/CSimpleMemoryPool.h gets one opt-in, FABLE_RETAIL_CSIMPLEMEMORYPOOL_COMPLETE: the two constructors of CMemoryBlock, `Free` and the private members above. Off by default, no layout change. The two asserts of the header keep their line numbers (FABLE_STATIC_ASSERT_AT), so no includer's object changes. INCL

**Two casts.** `CArea::GetDataPointer` and `Free` step over the 16-byte header by address, as FableWin does; each has one reinterpret_cast. The rows had more of them before.

**Two functions without a landed row** stand in the unit because retail's file has them there: `CMemoryBlock(unsigned char*, unsigned long)` at 0x00A5C6B0 and `Free` at 0x00A5C700. Their code equals Fable.exe there (40 and 30 bytes). They can get rows of their own in a later kit.

**Five rows are in the kit for their test only: 0x00A25970, 0x00A25B20, 0x00A26290, 0x00A265B0 and 0x00A4C1C0.** Their code does not change. The behaviour test of 0x00A25970, C3DAnimationInfo's constructor, includes the file of 0x00A5C5E0 and defined four pool functions of its own beside it. That file holds the whole pool now, so the names would be defined twice. The test takes the pool's functions from the file and builds its two blocks with the real constructor; it checks the same 128 cases as before. The other four rows have no edit at all: their tests, like that of 0x00A5C5E0, only include this one, so they run with the changed text and are checked with it.

**The kind of 0x00A5C5C0.** SELECTION

## 2. No second definition outside the kit

The census of all landed objects was read for the 13 names, for the two old names and for the two functions without a row. No landed object outside the kit defines any of them, strong or pick-any. No landed caller uses the old names: 0x00A50C20 and 0x00A5C7E0 call Reset, 0x00A50C20 calls CalculateMemoryAllocatedByClient, all in the PDB spelling. STRONGDEF

No row outside the kit includes one of the 13 files. One test does, that of 0x00A25970 (above); it is in the kit.

## 3. Checks

- The own functions of all 18 rows are byte-equal before and after.
- Copies that differ from their landed row: 0 now (`pk_all.py`). HEADNEQ
- Class tables: VTAB
- Names against the PDBs (`pdb_sig_check.py`): SIGS
- Behaviour tests: BUILT.
- Local classes (`local_models.py`): LOCAL
- Pre-check with LAND_PRE=1 and step 7b (`logs/precheck.log`): passed. Full gate: `logs/land_check.log`.

## Outside copies

OUTSIDE

## Landing

- Queue subject: land: CSimpleMemoryPool's functions share one unit
- Body: retail compiled them in one file. The file of 0x00A5C570 holds them on the shared header now, with the private helpers that both PDBs have, and twelve rows include it. Four wrong class tables are right, Reset and CalculateMemoryAllocatedByClient have their real names, and a forced helper is gone.
