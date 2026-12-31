# C_ONE_06D: the CPersistContext Transfer functions and the world map loader keep one name for every callee

Fourth part of C_ONE_06 (first called the first part of C_ONE_12). 7 rows with a new text; 7 rows proven by the builder with the owners it adds. 2 shared headers, only added lines, each addition behind a switch that is off by default. No own function changes a byte or a call target. No new row, no new flag for the compiler. No asm, no volatile.

Four addresses had two names, now one each:

| address | name | old spelling and who used it |
|---|---|---|
| 0x00404500 | `CPersistContext::CheckCRC(const char*)` | `PrepShadow(int)` in 0x0045228F |
| 0x0044FC00 | `CDefString::TransferBinaryIn(CDataInputStream&)` | `CShadowSceneB::Put(int)` in 0x0045228F |
| 0x0040F8A0 | `CPersistTraits<unsigned long>::TransferBinaryIn(CMemoryDataInputStream&, unsigned long&)` | the same with pointers, in 0x005079C0 and 0x004FDE80 |
| 0x0051D350 | `vector<CRegion>::resize(unsigned int, const CRegion&)` | `CRetailVector<CRegion>::resize` in 0x005079C0 |

**On top: exceptions, open work and what needs reading**

- **Four unused copies** have other bytes than their homes. The coordinator allowed exactly these (docs/journal/2026-11/COORDINATION_LOG.md, 31 December: 0x00675E20 in "C_ONE_06B landed; decision for 0x00675E20" and "0x00675E20 goes to C_ONE_12 with its homes"; 0x005079C0 in "Decision for 0x005079C0: one unused copy may differ").

  | copy | in row | bytes | home | bytes |
  |---|---|---|---|---|
  | `CPersistContext::Transfer<unsigned long>` | 0x00675E20 | 60 | 0x00431020 | 65 |
  | `CPersistContext::Transfer<long>` | 0x00675E20 | 60 | 0x00431102 | 65 |
  | `CPersistContext::Transfer<bool>` | 0x00675E20 | 62 | 0x0043314A | 67 |
  | `CPersistContext::Transfer<unsigned long>` | 0x005079C0 | 60 | 0x00431020 | 65 |

  - No relocation in either object refers to any of them.
  - The difference is the store of zero into `DefaultVal` of the traits object. The source has it; the compiler drops it because the body of the reader is visible in the unit.
  - That body has to be visible: without it 0x005079C0 has 644 bytes for the 612 of Fable.exe, 0x00675E20 has 2,012 for 1,912, and with only the bool reader hidden 1,950 (logs/controls_06D.log).
  - logs/emu_transfer.py runs home and copy side by side (logs/emu_transfer.log): 120 runs for each, all blocks ran, 8 of 9 mistakes found. The ninth changes the object pointer handed to the reader, which overwrites that register in its first instruction.
  - Step 6b reads them against their real homes since 805a12fbdd (docs/journal/2026-11/COORDINATION_LOG.md, "Step 6b reads a changed copy against its real home; C_ONE_06D can go on"): 0 clashes. harmless_copy.py accepts all four, 0 stops (logs/HARMLESS.txt).
  - T3_ADD.tsv books the three homes as pick-any debt with the emitting rows. DIFFCOPY_OK.txt and DIFFCOPY_REF.tsv list the four copies.
  - At HEAD 0x00675E20 has strong copies of these three functions with 68, 68 and 70 bytes, and one of 0x0045228F with 60 for 55. Those are gone.
- **Not changed by this kit:** 0x00675E20 has four more unused pick-any copies that differ from their homes, the same as at HEAD: 0x00466A47 and 0x004657F2 (49 for 46 bytes), 0x00431493 and 0x00466813 (56 for 53).
- **Four homes go from strong to pick-any as template instances:** 0x00431020 0x00431102 0x0043314A 0x0045228F. Size and entry alignment stay the same (logs/align_leaf.py).
  - Landed 0x00520670 0x00521620 0x00524EC0 0x00524290 0x004C84B0 0x004CA390 hold copies of the first three. They are pick-any and nothing refers to them; not changed here.
  - **The ship check prints a STOP line for this and ends with rc 0:** step 6b counts 28 definers of the new names, 3 identical, 7 booked as debt, and 18 lines for these nine landed copies, which are the same as at HEAD (each is read against the home and against 0x00675E20).
- **0x004FDE80 keeps HEAD's test (MODEL_TESTS.tsv), open work.** Its own function is unchanged, only the name of 0x0040F8A0 and the classes around it change. HEAD's test holds its own copy of the function, so it is not evidence for the row. The row also keeps local classes for CPersistTraits, CPersistContext, CRegion and the vector, as at HEAD.
- **6 tests run the row's own object:** 0x00431020 0x00431102 0x0043314A 0x0045228F 0x005079C0 0x00675E20.
- **Wrong variants: 31, all 31 fail** (logs/WRONG_VARIANTS.txt).
- **Copies without a home: 9** (logs/COPY_NOHOME.tsv). Same bytes found in Fable.exe: 2 (no proof of the name); not found: 3; too short to search: 4. The own function calls none of them. The 5 with a comparable name have a form that is landed already, and other landed objects have another form (logs/COPY_FULL.tsv, 52,441 objects).
- **Names:** one line in DESCRIPTIVE.tsv, 0x0051D350, an instance of the STLport vector. The other three names are in the PDB name sets.
- **EXPECTED_MOVES.tsv is changed by script** (logs/expmoves.py), as in C_ONE_06B. 2 moves: 1 to agree_pdb, 1 to agree_descriptive. The pre-check measures exactly these 2.

## Controls

Each was taken out once and the row compiled again (logs/controls_06D.log, logs/controls_06D.txt). Sizes are bytes with / without.

- **0x005079C0:** visible body of `TransferBinaryIn`: 612 / 644.
- **0x00675E20:** FABLE_RETAIL_CPERSISTTRAITS_BINARYIN_BODY (existing) 1,912 / 2,012; FABLE_RETAIL_CPERSISTTRAITS_BOOL_BINARYIN_NOINLINE (existing) 1,912 / 1,950; FABLE_RETAIL_CPERSISTTRAITS_BOOL_CLASS_CTOR (new): own function equal both ways. It gives the bool traits the constructor that the home 0x0043314A uses, so that the class has one definition.
- **0x00431020 0x00431102 0x0043314A 0x0045228F:** `#pragma optimize("s", on)`: 65 / 79, 65 / 79, 67 / 78, 55 / 60. The small function that takes the address makes the compiler emit the template instance, in the form of landed 0x00431061.
- **Controls that go:** the noinline stand-in for `TransferBinaryIn` in 0x005079C0 and 0x004FDE80 (`auto_inline(off)`), the forced inline of `Transfer` in 0x005079C0, `#pragma optimize("y", off)` in 0x00431020 and 0x00431102.

## Cures tried for the unused copies

Cures tried for 0x00675E20 0x00431020: `#pragma optimize` "s", "y" on and "y" off at the end of the file: always 60 bytes; without the visible body of the readers both have the 65 bytes of the home, and then Transfer has 2012 bytes for 1912.

Cures tried for 0x00675E20 0x00431102: `#pragma optimize` "s", "y" on and "y" off at the end of the file: always 60 bytes; without the visible body of the readers both have the 65 bytes of the home, and then Transfer has 2012 bytes for 1912.

Cures tried for 0x00675E20 0x0043314A: `#pragma optimize` "s", "y" on and "y" off at the end of the file: always 62 bytes, with and without the constructor of CPersistTraits<bool>; without FABLE_RETAIL_CPERSISTTRAITS_BOOL_BINARYIN_NOINLINE the copy has the 67 bytes of the home, and then Transfer has 1950 bytes for 1912.

Cures tried for 0x005079C0 0x00431020: `inline` in place of FABLE_FORCEINLINE, the size and frame pragmas of the home, the traits constructor that sets DefaultVal, the body of TransferBinaryIn before, after and at the end of the file: always 60 bytes. Only without the visible body the copy has the 65 bytes of the home, and then LoadGameState has 644 bytes for 612.

## Shared headers

| header | addition, each behind its own switch |
|---|---|
| engine/CPersistTraits.h | FABLE_RETAIL_CPERSISTTRAITS_BOOL_CLASS_CTOR: the default constructor of the bool traits |
| engine/CRegion.h | FABLE_RETAIL_CREGION_TRANSFERGAMESTATE: the declaration of `TransferGameState` 0x006BC290, and `CWorldMap` as a friend |

Header proof by the builder: 1,145 includers read (headers reached over up to three including headers); the text after preprocessing differs in 2, and all 2 are among the 7 proven rows. None is proven only because of that.
**Deeper than the builder's three include levels: no row.** 1,142 landed rows reach one of the two headers at any depth by my count, all of them within three levels (logs/hdrdeep.py).

## Checks

Head `53ac4b39fa` (FullDecomp). Build, tests and pre-check ran on it. Stage hash (sha1 over path and sha1 of FILES.tsv): `e09abb8bacce7df47ee945bfbcf6ca2d992661b3`, 15 files, each equal to its hash.

Result lines as printed (logs/finish.log, logs/precheck.log):

```
strict leaf + headers: 7 / 7 MATCH or RELOCATION_MATCH with PASS
KIT_TESTS C_ONE_06D 7 rows, 0 not PASS
OWNLINK C_ONE_06D: 7 owner objects: new rc=0 LNK2005/LNK1169 lines=0; HEAD rc=145 LNK2005/LNK1169 lines=6; gained 0
strong-definition pre-check: 7 row objects, 12 self hits compiled, 0 clashes, 0 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
CALLTARGETS C_ONE_06D: 223 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
class tables with the kit's name tables: 0 objects, 0 bad
PKGATE C_ONE_06D PASS
vthead C_ONE_06D: 0 objects, 0 refused
56778 rows read; orphans: 0
KIT_C_ONE_06D_PRECHECK_PASS
```

The 7b line above links one object per row. With one object per unit, as the final link has them (logs/ownlink_unit.sh): `OWNLINK C_ONE_06D: 7 owner objects: new rc=0 LNK2005/LNK1169 lines=0; HEAD rc=145 LNK2005/LNK1169 lines=6; gained 0`.

## Not checked

- The full gate was not run (no DATUM_WITNESSES.tsv in the kit).
- No test on the own object of 0x004FDE80. The game was not run.

## Landing

- Queue subject: `land: persist transfers and the world map loader keep one name for each callee`
- Body: `CheckCRC, the CDefString and unsigned long readers and the region vector's resize are called by their own names. The four Transfer functions and the loader take their classes from the shared headers. No own function changes a byte.`
