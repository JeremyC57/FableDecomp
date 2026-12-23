# NE3_BANK_LISTS_1: the four lists of a sound bank and their keyed bases are classes of libpk

Built at BASE with `respell_batch.py prep / build --headers` (hand row edits: `logs/edits.patch`). Names and class models only; no function byte changes and no behaviour change is known.

**For the coordinator to decide: eight home changes** (HOME_CHANGE.tsv, from strong to pick-any). They are inline functions of the shared header libpk/CStreamSoundBank.h, and retail has each of them inline in the bank's constructor 0x00C0EDF0 or destructor 0x00C0ECE0, and also out of line. The pre-check refuses these eight lines until home_change.py names them; that is the only refusal expected.

| row | function | the same body inline in retail | what still uses the out-of-line copy |
|---|---|---|---|
| 0x00C0FDF0 | ??0CBufferedSampleList | 0x00C0EE35 to 0x00C0EE4F in 0x00C0EDF0, member +0x38 | nothing: no call, jump or data word names it |
| 0x00C0FE90 | ??0CDriverList | 0x00C0EE54 to 0x00C0EE78 in 0x00C0EDF0, member +0x50 | nothing |
| 0x00C0FEE0 | ??0CDeferredTriggerList | 0x00C0EE7D to 0x00C0EE97 in 0x00C0EDF0, member +0x60 | nothing |
| 0x00C0FF30 | ??0CDriverGroupList | 0x00C0EE9C to 0x00C0EEBC in 0x00C0EDF0, member +0x74 | nothing |
| 0x00C0FE40 | ??1CBufferedSampleList | 0x00C0ED94 to 0x00C0EDAE in 0x00C0ECE0 | call at 0x00C0FF83 (deleting destructor 0x00C0FF80); jumps of the unwind funclets at 0x012110B5 and 0x01211131 |
| 0x00C0F580 | ??1CDriverList | 0x00C0ED74 to 0x00C0ED8E in 0x00C0ECE0 | call at 0x00C0FB83 (0x00C0FB80); jumps at 0x012110C0 and 0x01211144 |
| 0x00C0F780 | ??1CDeferredTriggerList | 0x00C0ED54 to 0x00C0ED6E in 0x00C0ECE0 | call at 0x00C0FBA3 (0x00C0FBA0); jumps at 0x012110CB and 0x01211157 |
| 0x00C0F980 | ??1CDriverGroupList | 0x00C0ED34 to 0x00C0ED4E in 0x00C0ECE0 | call at 0x00C0FBC3 (0x00C0FBC0); jumps at 0x012110D6 and 0x0121116A |

With the shared classes 0x00C0EDF0 and 0x00C0ECE0 compile to retail's bytes and emit the same eight copies, equal to retail.

**Lists** (libpk/CStreamSoundBank.h, opt-in FABLE_RETAIL_BANK_LISTS)
- +0x38 CBufferedSampleList, table 0x012B2560, sorted by CBufferedSample::GetPosition (+0x28); keyed base 0x012B2440
- +0x50 CDriverList, table 0x012B2350, by CDriver::GetSample (+4); keyed base 0x012B2488
- +0x60 CDeferredTriggerList, table 0x012B23A0, by CDeferredTrigger::GetKey (+0); keyed base 0x012B24D0
- +0x74 CDriverGroupList, table 0x012B23F0, by CDriverGroup::GetNumber (+4); keyed base 0x012B2518. Its container is a PKCTRRedblackTree itself, built with an allocator (0); the other three have a PKCTRMorphable, built with the mode 1.

**The queued event is a deferred trigger.** The items of the third list were landed as CQueuedEvent {type, time, data}. The bank is an LHA::CBank (Ego_r and FableWin type records; table 0x012B25A8, base 0x012B221C). Its slot 3 is RemoveDeferredTriggerTable(), here 0x00C0EA10, which empties this list, and its slot 4 is GetDeferredTriggerParams(uint, uint& offset, uint& size), here 0x00C0E6B0, which looks one up by its first word and hands out the other two. The loaders (0x00C16D90, 0x00C16F00, 0x00C17400, 0x00C17640) make the items from Key, Offset and Length of the bank's lookup table. So the class is CDeferredTrigger {m_key, m_offset, m_size} and the list CDeferredTriggerList; five functions landed over CQueuedEvent and one unwind row follow. The class name itself is descriptive.

**What was wrong.** 55 of the functions had no common class: tables as class names (CVtable_012b2560 and so on), shared stand-ins (??1T@@QAE@XZ, ?ScalarDeletingDestructor_...@T), free functions for the comparators, and four deleting destructors stood in CLandscapeBackgroundPatch, a class of the landscape engine. The bank's constructor and destructor each had their own models of all four lists.

**PKCTRMultiKeyedList** is a new class of libpk/PKCTRKeyedList.h (opt-in FABLE_RETAIL_PKCTRMULTIKEYEDLIST). The drivers' comparators differ from those of the keyed list: 0x00C0F660 IsEqual compares the two addresses, 0x00C0F680 IsLess orders drivers of one sample by address. So the list takes several drivers with one sample. The other four functions are as in PKCTRKeyedList. The two event lists of 0x00C14E40 / 0x00C14F90 use the same form (tables 0x012B28D8 and 0x012B2968, a later kit).

**Destructors.** All are written out in the headers. For the keyed classes retail's bytes do not tell whether the author wrote one (as in NE3_ITEM_LISTS_1). The lists' own destructors store their own table first, which VC7.1's implicit destructor does not.

**Units.** Each list's constructor row holds its five functions (constructor, destructor, deleting destructor, and the two destructors of its keyed base); the other sixteen are Option S thin rows (HOME_CHANGE.tsv has only the eight rows of the table above). Twelve of them get `/EHsc` (CATALOG_EDITS.tsv): with it the deleting destructors call the destructor, as retail does.

**Tables as emitted.** Every entry of the lists' tables that the units emit was compared with Fable.exe: each names the landed function at that address (18 slots, 11 tables).

**Names.** libpk has no PDB or RTTI: descriptive, DESCRIPTIVE.tsv. The item classes CDriver, CDriverGroup and CBufferedSample are landed names. New: CDeferredTrigger, PKCTRMultiKeyedList.

**Tests.** 55 list rows run their own code now, with one small container and plain items; before, most only printed PASS or tested a model. 121 wrong bodies were tried and none passes (logs/mutants.log). Nine unwind funclets run their parent's test. The tests of 0x00C0ECE0 and 0x00C0EDF0 are unchanged, still models of their own.

**Left open.** The bank itself keeps its address names (0x00C0EDF0, 0x00C0ECE0) and CScriptHost, and its members 0x00C0EA10, 0x00C0E6B0 and 0x00C0E9E0 keep their own models with the old words (no name in an object comes from them); the views CDriverList and CDriverGroupList in libpk/CScriptHost.h stay with them until the bank's own kit. Two functions of this family have no row and no manifest entry: 0x00C0F290, 18 bytes, constructor of PKCTRList<CDeferredTrigger> (stores table 0x012B22C8), and 0x00C0F3A0, the same for PKCTRList<CDriverGroup> (table 0x012B2308).

**Tracker.** MOVES

## Landing
- Queue subject: `land: the four lists of a sound bank and their keyed bases are classes of libpk, 93 rows (NE3_BANK_LISTS_1)`
- Body: `The lists had table addresses as class names, and four of their functions stood in a landscape class. The drivers' list takes several items with one key, so it gets a keyed base of its own.`
