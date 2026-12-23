# NE3_SYSTEM_LIST_1: the list of the banks of the sound system and its two base classes are classes of libpk

Built at BASE with `respell_batch.py prep / build --headers` (row edits: `logs/edits.patch`). Names and class models only; no function byte changes and no behaviour change is known.

**For the coordinator to decide: four home changes** (HOME_CHANGE.tsv, from strong to pick-any), of the kinds of NE3_EVENT_LISTS_1. The pre-check refuses these four lines until home_change.py names them; that is the only refusal expected.
- 0x00C0A660 and 0x00C0A160, constructor and destructor of CSoundSystemList. Retail has the constructor inline in 0x00C094A0 (from 0x00C094C1: the address of the tree at +8 goes to +4, the tree is built, 0x012B1C98 is stored) and the destructor inline in 0x00C09380; nothing calls the constructor's own copy.
- 0x00C0A250 and 0x00C0A300, IsKeyEqual and IsKeyLess of the class template PKCTRUnkeyedList, instantiated in their rows.

**The classes.** `libpk/CSoundSystemOwner.h` has CSoundSystemList since NE3_BANK_CLASS_1; no header changes here.

| table | class | was |
|---|---|---|
| 0x012B1C98 | CSoundSystemList, member +0x04 of CSoundSystem | CVtable_012b1c98 |
| 0x012B1DE0 | PKCTRUnkeyedList<CStreamSoundBank> | CVtable_012b1de0 |
| 0x012B1C00 | PKCTRList<CStreamSoundBank> | CVtable_012b1c00, PKCTRList<CUnprovenListItem_012b1c00> |

The three tables hold the same functions but for slot 4 (and slots 0 to 3 and 16, which the lowest one leaves pure). Slot 10, ForEach, and Remove had the right class already; the other members of the same list were functions of CTCCreatureNavigation, CLandscapeBackgroundPatch, `T`, or generated link-only names, so no caller could reach them by the name of the list.

**Evidence.** The list holds the banks: the bank's constructor 0x00C0EDF0 adds itself, its destructor 0x00C0ECE0 takes itself out, 0x00C08A00 deletes the first one until the list is empty. It has no key: IsEqual and IsLess compare the addresses, IsKeyEqual and IsKeyLess only report "Cannot resolve access to a key object in a list!" with PKCTRList.h and the lines 39 and 44. The same class template is read in retail for the atmospheres (NE3_EVENT_LISTS_1).

**Other selection changes.** These rows also go from NODUPLICATES to ANY and are not in HOME_CHANGE.tsv: 0x00C098D0, 0x00C09DB0, 0x00C09E40, 0x00C09E50, 0x00C09E60, 0x00C09EA0, 0x00C09F10, 0x00C0A1B0, 0x00C0A220, 0x00C0A240, 0x00C0A470, 0x00C0A530. They are members of the class templates and deleting destructors.

**Units.** 0x00C0A660 holds five functions of the list and of the class below it; 0x00C0A160, 0x00C0A470, 0x00C09DB0 and 0x00C0A530 are Option S thin rows of it. The deleting destructors and 0x00C09DB0 get `/EHsc` (CATALOG_EDITS.tsv): with it they call the destructor, as retail does.

**Not in this kit.** The constructor 0x00C094A0 and the destructor 0x00C09380 of the sound system still have models of the list of their own; they follow with the options of LHA::CSystem::Initialise in the next kit. The constructors 0x00C09E20 and 0x00C0A510 of the two lower classes have no row.

**Tests.** All 21 rows run their own code now; before, all tested a copy or only printed PASS. MUTN wrong bodies were tried and none passes (logs/mutants.log). The four unwind funclets run their parent's test.

**Tracker.** MOVES

## Landing
- Queue subject: `land: the list of the sound system's banks and its base classes are classes of libpk, 21 rows (NE3_SYSTEM_LIST_1)`
- Body: `Its members were functions of creature navigation, a landscape patch and generated names. No byte changes.`
