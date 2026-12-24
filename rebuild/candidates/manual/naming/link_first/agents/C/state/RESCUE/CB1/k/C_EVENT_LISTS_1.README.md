# C_EVENT_LISTS_1: the three lists of the atmosphere system and their base classes are classes of libpk

Account C link-first kit, 39 rows: 31 rows with code of their own and 8 rows that are unwind code of some of them. Built from account A's hand-over (NE4, agents/A/WIP/NE4/EVENT_LISTS_1) and the reader's replay of it, on the landed C_ATMOS_1. Names and class models only: the function of every row keeps its bytes. No header changes; the classes landed with C_BANK_LISTS_1 and C_ATMOS_1.

## What was wrong

The 31 functions had table addresses as class names (`CVtable_012b28d8`, `CVtable_012b29b0`), shared stand-ins (`T`), free functions, two "NScript" names (CreatePredicateChain and BuildFilterPredicate for the two error functions), `CItemCollectionOwner_00c156a0`, and three deleting destructors stood in CLandscapeBackgroundPatch, a class of the landscape engine.

## The three lists

- PKCDeferredBank +0x10, **CSoundAtmosList**, table 0x012B29B0: the atmospheres of the system. It has no key; its base PKCTRUnkeyedList<CSoundAtmos> has the table 0x012B2920, and PKCTRList<CSoundAtmos> has 0x012B2888.
- PKCDeferredBank +0x40, **CSoundAtmosBankChannelList**, table 0x012B28D8: the channels of all atmospheres, by the bank of the driver group that they play. Its base PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank> has the table 0x012B2968, and PKCTRList<CSoundAtmosChannel> has 0x012B2848.
- CSoundAtmos +0x08, **CSoundAtmosChannelList**, table 0x012B46B8: the channels of one atmosphere. No key; base table 0x012B4670.

**PKCTRUnkeyedList in Fable.exe.** Its two key comparators report that a key object in a list cannot be resolved, and give PKCTRList.h with the lines 39 and 44 as their place. So this class stood in PKCTRList.h itself. The rows use the shared CString of engine/CString.h now (each had its own model), and with it the name g_pfnAssertHook for 0x0143BB2C.

**Which of two equal functions is whose.** ~PKCTRList, ~PKCTRUnkeyedList and ~PKCTRMultiKeyedList have the same seven bytes. The deleting destructor that calls each, and the class table that holds that deleting destructor, tell them apart: 0x00C15150 from 0x00C15270 (table 0x012B2848), 0x00C15170 from 0x00C158E0 (0x012B2968), 0x00C15440 from 0x00C158A0 (0x012B2920), 0x00C2CD90 from 0x00C2CFC0 (0x012B4670).

The names are descriptive (DESCRIPTIVE.tsv): libpk has no PDB and no RTTI.

## Four home changes on A's MAY list (851f6d273a)

The homes 0x00C154F0, 0x00C15900, 0x00C15950 and 0x00C159A0, inline functions of libpk/CSoundAtmos.h, go from strong to pick-any (HOME_CHANGE.tsv). HOMEX

| Row | Function | Inline in Fable.exe in | What still uses the home, so that it stays reachable by its name |
|---|---|---|---|
| 0x00C15900 | ??0CSoundAtmosList | the system's constructor 0x00C14E40, member +0x10 | nothing: no call, jump or data word names it |
| 0x00C159A0 | ??0CSoundAtmosBankChannelList | 0x00C14E40, member +0x40 | nothing |
| 0x00C15950 | ??1CSoundAtmosList | the system's destructor 0x00C14F90, member +0x10 | the call at 0x00C159F3 (deleting destructor 0x00C159F0) and the jumps at 0x01211A0D and 0x01211A7A (unwind code) |
| 0x00C154F0 | ??1CSoundAtmosBankChannelList | 0x00C14F90, member +0x40 | the call at 0x00C15663 (deleting destructor 0x00C15660) and the jumps at 0x01211A20 and 0x01211A85 (unwind code) |

**Selection changes by the language rule (step 7d).** These homes are members of class templates or deleting destructors, which the compiler always emits pick-any; they go from strong to pick-any: 0x00C15150, 0x00C15170, 0x00C151A0, 0x00C151B0, 0x00C151C0, 0x00C15200, 0x00C15270, 0x00C15440, 0x00C155B0, 0x00C155D0, 0x00C155F0, 0x00C15620, 0x00C15640, 0x00C15660, 0x00C156A0, 0x00C15710, 0x00C15730, 0x00C15740, 0x00C157F0, 0x00C158A0, 0x00C158E0, 0x00C159F0, 0x00C2CE30, 0x00C2CE50, 0x00C2CE60, 0x00C2CF10, 0x00C2CFC0.

SELX

## Units and flags

0x00C15900 and 0x00C159A0 hold the five functions of their list: constructor, destructor, deleting destructor, and the two destructors of the class below it. The other eight rows are Option S thin rows on them.

Seven rows get `/EHsc` (CATALOG_EDITS.tsv: old value none, new `/O2 /Oy /W3 /EHsc`): 0x00C15170, 0x00C15440, 0x00C15660, 0x00C158A0, 0x00C158E0, 0x00C159F0 and 0x00C2CFC0. With it the deleting destructors call the destructor, as in Fable.exe. The builder reads flags from the committed catalog, so the seven catalog lines stood in one local commit during the build. That commit is dropped and was never pushed; pre-check and gate ran on plain FullDecomp-C.

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All 31 are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Class tables.** TABLES The ten entries that C_ATMOS_1 left open (0x00C15270, 0x00C2CFC0, 0x00C15200, 0x00C151C0, 0x00C151A0, 0x00C151B0, 0x00C2CE30, 0x00C2CE50, 0x00C2CE60, 0x00C2CF10) name their functions now.
- **Copies.** usedcopies.py finds no used copy in the objects that differs from its home.
- **Copies outside the kit (step 6b).** OUTSIDE
- **Tests.** The 31 rows run their own code; before, most only printed their line or tested a model. The 8 unwind rows run the test of their parent. A's agent tried 74 wrong bodies on them, and none passed (agents/A/WIP/NE4/EVENT_LISTS_1/mutants.log; not repeated here). TESTX
- **Including rows (--headers).** INCL
- **Local models.** LOCALS

**Names closed.** EXPECTED_MOVES.tsv: MOVES. No name of A's wait list.

**LEFT.tsv.** LEFTX

## Open work

- 0x00C15180, 21 bytes, the constructor of PKCTRList<CSoundAtmosChannel> (stores the table 0x012B2848), has no row and no manifest entry.
- The system's own constructor 0x00C14E40 and destructor 0x00C14F90 still have models of these lists. They come with the table 0x012B29F8 in a later kit.

**Not checked.** The game was not run.

## Landing

- Queue subject: land: the lists of the atmosphere system and their base classes are classes of libpk
- Body: 31 functions and 8 unwind rows had table addresses, shared stand-ins or a landscape class as their class. Two of the three lists have no key; the message in Fable.exe says so. Four inline functions become pick-any (A's MAY list), seven rows get /EHsc. Every own function still equals Fable.exe. Lands after C_ATMOS_1.
