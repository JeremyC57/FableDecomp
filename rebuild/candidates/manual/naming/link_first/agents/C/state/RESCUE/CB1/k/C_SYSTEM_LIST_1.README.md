# C_SYSTEM_LIST_1: the list of the banks of the sound system and its two base classes are classes of libpk

Account C link-first kit, 25 rows: 21 rows with code of their own and four rows that are unwind code of some of them. Built from account A's hand-over (NE4, agents/A/WIP/NE4/SYSTEM_LIST_1) and the reader's replay of it, on the landed C_BANK_CLASS_1. Names and class models only: the function of every row keeps its bytes. No header changes; CSoundSystemList stands in libpk/CSoundSystemOwner.h since C_BANK_CLASS_1.

## What was wrong

The members of one list were functions of CTCCreatureNavigation and CLandscapeBackgroundPatch, of the shared stand-in `T`, or had generated names. No caller could reach them by the name of the list.

## The classes

| Table | Class | Was |
|---|---|---|
| 0x012B1C98 | CSoundSystemList, member +0x04 of CSoundSystem | CVtable_012b1c98 |
| 0x012B1DE0 | PKCTRUnkeyedList<CStreamSoundBank> | CVtable_012b1de0 |
| 0x012B1C00 | PKCTRList<CStreamSoundBank> | CVtable_012b1c00, PKCTRList<CUnprovenListItem_012b1c00> |

The list holds the banks: the bank's constructor 0x00C0EDF0 adds itself, its destructor 0x00C0ECE0 takes itself out, and 0x00C08A00 deletes the first one until the list is empty. It has no key: IsEqual and IsLess compare the addresses, IsKeyEqual and IsKeyLess only report that a key object in a list cannot be resolved, with PKCTRList.h and the lines 39 and 44 as their place. The lists of the atmospheres (C_EVENT_LISTS_1) use the same class template.

The names are descriptive (DESCRIPTIVE.tsv): libpk has no PDB and no RTTI.

## Two home changes on A's MAY list (851f6d273a)

The homes 0x00C0A160 and 0x00C0A660, inline functions of libpk/CSoundSystemOwner.h, go from strong to pick-any (HOME_CHANGE.tsv). HOMEX

| Row | Function | Inline in Fable.exe | What still uses the home, so that it stays reachable by its name |
|---|---|---|---|
| 0x00C0A660 | `??0CSoundSystemList` | 0x00C094C1 to 0x00C094E6, in the system's constructor 0x00C094A0 | nothing: no call, jump or data word names it |
| 0x00C0A160 | `??1CSoundSystemList` | 0x00C09467 to 0x00C09485, in the system's destructor 0x00C09380 | the call at 0x00C0A473 (deleting destructor 0x00C0A470) and the jumps at 0x01210B8C and 0x01210BC4 (unwind code) |

**Selection changes by the language rule (step 7d).** These homes are members of class templates or deleting destructors, which the compiler always emits pick-any; they go from strong to pick-any: 0x00C098D0, 0x00C09DB0, 0x00C09E40, 0x00C09E50, 0x00C09E60, 0x00C09EA0, 0x00C09F10, 0x00C0A1B0, 0x00C0A220, 0x00C0A240, 0x00C0A250, 0x00C0A300, 0x00C0A470, 0x00C0A530.

SELX

## Units and flags

0x00C0A660 holds five functions of the list and of the class below it; 0x00C0A160, 0x00C0A470, 0x00C09DB0 and 0x00C0A530 are Option S thin rows of it.

Three rows get `/EHsc` (CATALOG_EDITS.tsv: old value none, new `/O2 /Oy /W3 /EHsc`): 0x00C09DB0, 0x00C0A470 and 0x00C0A530. With it the deleting destructors call the destructor, as in Fable.exe. The builder reads flags from the committed catalog, so the three catalog lines stood in one local commit during the build. That commit is dropped and was never pushed; pre-check and gate ran on plain FullDecomp-C.

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All 21 are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Class tables.** TABLES
- **Copies.** usedcopies.py finds no used copy in the objects that differs from its home.
- **Copies outside the kit (step 6b).** OUTSIDE
- **Tests.** The 21 rows run their own code; before, all tested a copy or only printed their line. The four unwind rows run the test of their parent. A's agent tried 39 wrong bodies on them, and none passed (agents/A/WIP/NE4/SYSTEM_LIST_1/mutants.log; not repeated here). TESTX
- **Including rows (--headers).** INCL
- **Local models.** LOCALS

**Names closed.** EXPECTED_MOVES.tsv: MOVES. No name of A's wait list.

**LEFT.tsv.** LEFTX

## Open work

- The constructor 0x00C094A0 and the destructor 0x00C09380 of the sound system still have models of this list of their own. They follow in C_SYSTEM_INIT_1.
- 0x00C09E20 and 0x00C0A510, the constructors of the two lower classes, have no row.

**Not checked.** The game was not run.

## Landing

- Queue subject: land: the list of the sound system's banks and its base classes are classes of libpk
- Body: 21 functions and 4 unwind rows were functions of creature navigation, a landscape patch, a shared stand-in or generated names. Two inline functions become pick-any (A's MAY list), three rows get /EHsc. Every own function still equals Fable.exe. Built from account A's hand-over (NE4).
