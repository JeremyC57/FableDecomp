# NE3_EVENT_LISTS_1: the lists of the atmosphere system and their base classes are classes of libpk

Built at BASE with `respell_batch.py prep / build --headers` (hand row edits: `logs/edits.patch`). Names and class models only; no function byte changes and no behaviour change is known. No header changes: the classes landed with NE3_ATMOS_1 and NE3_BANK_LISTS_1.

**For the coordinator to decide: eight home changes** (HOME_CHANGE.tsv, from strong to pick-any). The pre-check refuses these eight lines until home_change.py names them; that is the only refusal expected.

| row | function | why pick-any | what still uses the copy out of line |
|---|---|---|---|
| 0x00C15900 | ??0CSoundAtmosList | inline in the system's constructor 0x00C14E40, 0x00C14E65 to 0x00C14E90, member +0x10 | nothing: no call, jump or data word names it |
| 0x00C159A0 | ??0CSoundAtmosBankChannelList | inline in 0x00C14E40, 0x00C14E95 to 0x00C14EAE, member +0x40 | nothing |
| 0x00C15950 | ??1CSoundAtmosList | inline in the system's destructor 0x00C14F90, member +0x10 | call at 0x00C159F3 (deleting destructor 0x00C159F0); jumps of the unwind funclets at 0x01211A0D and 0x01211A7A |
| 0x00C154F0 | ??1CSoundAtmosBankChannelList | inline in 0x00C14F90, member +0x40 | call at 0x00C15663 (0x00C15660); jumps at 0x01211A20 and 0x01211A85 |
| 0x00C15740, 0x00C157F0 | IsKeyEqual and IsKeyLess of PKCTRUnkeyedList<CSoundAtmos> | members of a class template; a template's function is pick-any wherever it is instantiated | the class tables 0x012B2920 and 0x012B29B0 |
| 0x00C2CE60, 0x00C2CF10 | IsKeyEqual and IsKeyLess of PKCTRUnkeyedList<CSoundAtmosChannel> | the same | the class tables 0x012B4670 and 0x012B46B8 |

**The three lists**
- PKCDeferredBank +0x10, CSoundAtmosList, table 0x012B29B0: the atmospheres of the system. No key; its base class PKCTRUnkeyedList<CSoundAtmos> has the table 0x012B2920, and PKCTRList<CSoundAtmos> 0x012B2888.
- PKCDeferredBank +0x40, CSoundAtmosBankChannelList, table 0x012B28D8: the channels of all atmospheres, by the bank of the driver group they play. Its base class PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank> has the table 0x012B2968, and PKCTRList<CSoundAtmosChannel> 0x012B2848.
- CSoundAtmos +0x08, CSoundAtmosChannelList, table 0x012B46B8: the channels of one atmosphere. No key; base table 0x012B4670.

**What was wrong.** The 31 functions had tables as class names (CVtable_012b28d8, CVtable_012b29b0), shared stand-ins (T), free functions, two "NScript" names (CreatePredicateChain and BuildFilterPredicate for the two error functions), CItemCollectionOwner_00c156a0, and three deleting destructors stood in CLandscapeBackgroundPatch, a class of the landscape engine.

**PKCTRUnkeyedList in retail.** Its two key comparators report "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h(39)" and "(44) : Error: Cannot resolve access to a key object in a list!". So retail has this class in PKCTRList.h itself. The rows use the shared CString of engine/CString.h now (before, each had its own model), and with it the name g_pfnAssertHook for 0x0143BB2C.

**Which of two equal functions is whose.** ~PKCTRList, ~PKCTRUnkeyedList and ~PKCTRMultiKeyedList have the same seven bytes. The deleting destructor that calls each one, and the class table that holds the deleting destructor, tell them apart: 0x00C15150 from 0x00C15270 (table 0x012B2848), 0x00C15170 from 0x00C158E0 (0x012B2968), 0x00C15440 from 0x00C158A0 (0x012B2920), 0x00C2CD90 from 0x00C2CFC0 (0x012B4670).

**Other selection changes.** These rows also go from NODUPLICATES to ANY and are not in HOME_CHANGE.tsv: 0x00C15150, 0x00C15170, 0x00C151A0, 0x00C151B0, 0x00C151C0, 0x00C15200, 0x00C15270, 0x00C15440, 0x00C155B0, 0x00C155D0, 0x00C155F0, 0x00C15620, 0x00C15640, 0x00C15660, 0x00C156A0, 0x00C15710, 0x00C15730, 0x00C158A0, 0x00C158E0, 0x00C159F0, 0x00C2CE30, 0x00C2CE50, 0x00C2CFC0. They are members of the class templates and deleting destructors.

**Units.** 0x00C15900 and 0x00C159A0 hold the five functions of their list (constructor, destructor, deleting destructor, and the two destructors of the class below it); the other eight are Option S thin rows. Seven rows get `/EHsc` (CATALOG_EDITS.tsv): with it the deleting destructors call the destructor, as retail does.

**Tables as emitted.** Every entry of every class table that the units emit was compared with Fable.exe: all copies are equal and each entry names the function of that address, also the ten that NE3_ATMOS_1 left open.

**Names.** libpk has no PDB or RTTI: descriptive, DESCRIPTIVE.tsv.

**Tests.** The 31 rows run their own code now; before, most only printed PASS or tested a model. 74 wrong bodies were tried and none passes (logs/mutants.log). The eight unwind funclets run their parent's test.

**Left open.** 0x00C15180, 21 bytes, the constructor of PKCTRList<CSoundAtmosChannel> (stores the table 0x012B2848), has no row and no manifest entry. The system's own constructor 0x00C14E40 and destructor 0x00C14F90 still have models of these lists; they come with the next kit, NE3_ATMOS_2 (the table 0x012B29F8).

**Tracker.** MOVES

## Landing
- Queue subject: `land: the lists of the atmosphere system and their base classes are classes of libpk, 31 rows (NE3_EVENT_LISTS_1)`
- Body: `The lists had table addresses as class names, and three of their functions stood in a landscape class. Two of them have no key; retail's own message says so. No byte changes.`
