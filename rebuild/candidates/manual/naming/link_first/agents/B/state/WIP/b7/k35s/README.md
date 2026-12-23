# B_STRONG_35: message-event, inventory-item and thing-search callers use the shared templates, and nine homes take or keep their real names as pick-any copies

Account B link-first kit (B7). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_STRONG_35.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at __BASE__. Gated at __GATED__.

**Problem.** The rows call shared templates and filter constructors by stand-ins, or define their own strong body of them; two homes had a neighbour's name.

**Rows (22, six groups; each stands alone).**

| Group | Rows | Change |
|---|---|---|
| Message events | 0x006AF290 0x006AF2B0 0x00969760 | homes, see below |
| Their callers | 0x009683A0 0x0091CDC0 0x00922600 0x009226B0 0x0092C5A0 0x0097D360 0x009415B0 0x008D04E0 | FindMostRecentMessage 0x008D46D0 / 0x0090DEE0 and the two filter constructors by their real names, from the shared headers |
| Inventory item vector | 0x005C1121 0x005C135E 0x005C1489 0x005C2831 | `std::fill`, `__copy_backward`, `__copy_backward_ptrs`, `_M_fill_insert` over NInventory::CItem, shared STLport |
| First thing by script name | 0x00963640 0x0097B900 0x00921630 | GetPFirstThing 0x0056D050 |
| All things with a script name | 0x004BAA50 0x004B26B0 | GetAllThings with the real list type |
| Strike event name | 0x00859A70 | the real file-local IsValidStrikeEventName 0x00856780 instead of an invented parser |
| Thing list | 0x004FE030 | shared list and vector; its strong stand-in ~CThingList goes, `~_List_base` 0x004AB490 is bound |

**Header edit (1), an opt-in, off by default.** engine/CMessageEventFilters.h `FABLE_RETAIL_CMESSAGEEVENTFILTERS_TARGETTED_UID_CTOR`: the UID constructor of CMessageEventFilter_IsTargettedAtThing (FableWin.pdb 0x02B00F90, one PDB),
expanded in place in 0x008D04E0. No other row defines the macro.

**Names.**
- 0x006AF290 is CMessageEventFilter_IsTargettedAtThing's constructor (Ego_r.pdb 0x006C9980, FableWin.pdb 0x02111E70; 13 landed callers bind it so). The file had the name of its byte twin 0x006AF2B0.
- 0x00969760 is `CAIStateGroupBase::AIAction_WaitForMessageCallback<CFilter_Bind2<IsOfType, IsTargettedAtThing> >` (both PDBs); it calls 0x008D46D0, the FindMostRecentMessage of the same filter. 0x0091A670 is the Bind3 instance.
- The four CItem functions are STLport spellings over the PDB class. FableWin.pdb holds `fill` 0x005C1121 (one PDB); no PDB holds the other three, so they have `DESCRIPTIVE.tsv` lines. 0x005C1489 has no direct retail caller; its element type follows from its callee 0x005C135E.
- 0x004BAA50: `GetAllThings<CThing, std::list<CThing*>, CThingFilter_HasAnyScriptName>` (both PDBs); its loop calls that filter, 0x006A74F0.

**Home changes, strong -> pick-any.** Each copy the kit's rows emit is IDENTICAL to its home (`logs/ALLCOPIES.txt`).
- 0x006AF290 and 0x006AF2B0: inline constructors with the body of engine/CMessageEventFilters.h. __OUTSIDE__
- 0x005C1121, 0x005C1489, 0x004BAA50, 0x00969760: explicit instantiations of shared templates.

**Copies.** `logs/ALLCOPIES.txt` compares 102 copies of landed homes that the kit's objects gain: 99 are IDENTICAL.
- Two in 0x0092C5A0 differ from their homes (`GetTC<CTCCreatureModeManager>` 0x005CC447, `PeekTC<const CTCEntityEvents>` 0x005D86E5). Nothing in the row refers to them; each is IDENTICAL to the copy of a landed row (0x008DEC80, 0x0096A260) and has a PK_DEBT line.
- `IsValidStrikeEventName` in 0x00859A70 is file-local, as in the landed 0x0085B720. Its instructions are those of 0x00856780; only the hash of the unnamed namespace differs, so the link never folds the two.
- 0x00963640 and 0x0097B900 use the existing opt-in `FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32`, so that their `??_G` of CIntelligentPointer<CThingCreatureBase> equals 0x004D6915.

**What stays open.** 0x006AF1E0 (the call operator of IsTargettedAtThing) is with the other account and not touched.

**EXPECTED_MOVES (__NM__).** __MOVES__

**Tests.** The rows' landed tests, unchanged.

## Landing

- Queue subject: land: B_STRONG_35, message-event, inventory-item and thing-search callers use the shared templates, 22 rows
- Body: 22 rows, one add-only opt-in in engine/CMessageEventFilters.h, 2 PK_DEBT lines, no test changed. No order with other kits.
