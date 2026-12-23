# B_STRONG_35: message-event, inventory-item and thing-search callers use the shared templates, and 12 homes take or keep their real names as pick-any copies

Account B link-first kit (B7). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_STRONG_35.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at __BASE__. Gated at __GATED__.

**Problem.** The rows call shared templates and filter constructors by stand-ins, or define their own strong body of them; two homes had a neighbour's name.

**Rows (27, ten groups; each stands alone).**

| Group | Rows | Change |
|---|---|---|
| Message events | 0x006AF290 0x006AF2B0 0x00969760 | homes, see below |
| Their callers | 0x009683A0 0x0091CDC0 0x00922600 0x009226B0 0x0092C5A0 0x0097D360 0x009415B0 0x0090CA60 0x008D04E0 | FindMostRecentMessage 0x008D46D0 / 0x0090DEE0 and the two filter constructors by their real names, from the shared headers |
| Inventory item vector | 0x005C1121 0x005C135E 0x005C1489 0x005C2831 | `std::fill`, `__copy_backward`, `__copy_backward_ptrs`, `_M_fill_insert` over NInventory::CItem, shared STLport |
| First thing by script name | 0x00963640 0x0097B900 0x00921630 | GetPFirstThing 0x0056D050 |
| All things with a script name | 0x004BAA50 0x004B26B0 | GetAllThings with the real list type |
| Strike event name | 0x00859A70 | the real file-local IsValidStrikeEventName 0x00856780 instead of an invented parser, and the file-local functor CGetMatchingStrikeEndEventName 0x0085B720 (FableWin.pdb) instead of an invented member class |
| Vector destructor helper | 0x00401400 | the compiler's own `??_I` (Ego_r.pdb), emitted by a `delete[]` of a class with a destructor, instead of a hand-written loop |
| Opinion attitudes | 0x00472033 0x0047200D | the destructor of `std::vector<EOpinionAttitudeType>` (FableWin.pdb, one PDB) and its caller, the deleting destructor of COpinionDeedReactionDef |
| List of things | 0x00615520 | the node constructor `_List_base<const CThing*>` of the shared STLport list |
| Hit flashes | 0x004E366B | `std::__destroy_aux` over NCreatureHitNotification::CFlash from the shared STLport header; the element's destructor is `~list<CWeaponTrailEntry>` 0x004DB5BB |
| Thing list | 0x004FE030 | shared list and vector; its strong stand-in ~CThingList goes, `~_List_base` 0x004AB490 is bound |

**Header edit (1), an opt-in, off by default.** engine/CMessageEventFilters.h `FABLE_RETAIL_CMESSAGEEVENTFILTERS_TARGETTED_UID_CTOR`: the UID constructor of CMessageEventFilter_IsTargettedAtThing (FableWin.pdb 0x02B00F90, one PDB),
expanded in place in 0x008D04E0. No other row defines the macro.

**Names.**
- 0x006AF290 is CMessageEventFilter_IsTargettedAtThing's constructor (Ego_r.pdb 0x006C9980, FableWin.pdb 0x02111E70; 13 landed callers bind it so). The file had the name of its byte twin 0x006AF2B0.
- 0x00969760 is `CAIStateGroupBase::AIAction_WaitForMessageCallback<CFilter_Bind2<IsOfType, IsTargettedAtThing> >` (both PDBs); it calls 0x008D46D0, the FindMostRecentMessage of the same filter. 0x0091A670 is the Bind3 instance.
- The four CItem functions are STLport spellings over the PDB class. FableWin.pdb holds `fill` 0x005C1121 (one PDB); no PDB holds the other three, so they have `DESCRIPTIVE.tsv` lines. 0x005C1489 has no direct retail caller; its element type follows from its callee 0x005C135E.
- 0x004BAA50: `GetAllThings<CThing, std::list<CThing*>, CThingFilter_HasAnyScriptName>` (both PDBs); its loop calls that filter, 0x006A74F0.

**Home changes, strong -> pick-any.** Each copy the kit's rows emit is IDENTICAL to its home (`logs/ALLCOPIES.txt`). Homes: 0x005C1121, 0x005C1489, 0x006AF2B0, 0x00969760, 0x00401400, 0x00472033, 0x00615520, 0x004E366B (8).
- 0x006AF2B0 is inline in retail: message_event_filters.obj supplies the function in both PDBs, and 0x009415B0, which Ego_r.pdb puts in ai_state_group_kid_play_hopscotch.obj, has it expanded. Home: `mov edx,[ecx+18h] ; mov [eax],edx ; mov ecx,[ecx+1Ch] ; mov [eax+4],ecx`; at 0x00941636 `mov ecx,[eax+18h]`, at 0x0094163D `mov edx,[eax+1Ch]`, both words into the filter on the stack. It stands in `HOME_CHANGE.tsv`, as does 0x00401400.
- 0x006AF290 stays strong: the same object supplies it in both PDBs and no place has it expanded. Its source holds the body, the header only declares it there and in 0x009683A0. __OUTSIDE__
- 0x005C1121, 0x005C1489, 0x004BAA50, 0x00969760, 0x00472033, 0x00615520, 0x004E366B: explicit instantiations of shared templates.
- 0x00401400 is a helper that VC7.1 writes itself, always pick-any. 218 landed objects hold a copy of it: 213 were compiled and are byte-equal to the home. Five differ, all five with the same 42 bytes: 0x0121A7CA, 0x0121F86F, 0x01228ED8, 0x0122A20A and 0x00CBFB7D. They are the compiler's own text too, built with a frame pointer: go to the end of the array, count down, step back by the element size, call the destructor, as the home does. Shown in the emulator (`DIFFCOPY_OK.txt`, `logs/EMU_VALID.txt`): every block of home and copy ran, and every planted mistake was found. The kit does not touch these rows; `DIFFCOPY_REF.tsv` names them.

**Copies.** `logs/ALLCOPIES.txt` compares 112 copies of landed homes that the kit's objects gain: 108 are IDENTICAL.
- Two unused copies in 0x0092C5A0 differ from their homes (`GetTC<CTCCreatureModeManager>` 0x005CC447, `PeekTC<const CTCEntityEvents>` 0x005D86E5), and so does the GetTC copy in 0x0090CA60. Nothing in the rows refers to them (in 0x0090CA60 the call is expanded in place: retail tests the presence bit and calls LowerBound directly); each has a PK_DEBT line that names the landed emitter: 0x008DEC80 for GetTC, 0x0096A260 for PeekTC (comdat_cmp: IDENTICAL, all bytes and relocation names are the same).
- 0x0090CA60 is ported whole from file-local models to the shared headers. It uses the existing opt-in `FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32`, so that its `??_G` of CIntelligentPointer<CThingAICreature> equals 0x004D6931. With it no landed row calls 0x0090DEE0 by a private name.
- `IsValidStrikeEventName` in 0x00859A70 is file-local, as in the landed 0x0085B720. Its instructions are those of 0x00856780; only the hash of the unnamed namespace differs, so the link never folds the two.
- 0x0097B900 uses the existing opt-in `FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32`, so that its `??_G` of CIntelligentPointer<CThingCreatureBase> equals 0x004D6915.

- `DIFFCOPY_REF.tsv` names 18 copies that landed rows, not edited here, hold: five of 0x00401400 (above) and 13 under the names 0x00472033 and 0x00615520 get. The twelve of `~vector<EOpinionAttitudeType>` (rows 0x0067C370 to 0x0067D6B0) are not called in their own object; they do the same as the home, which jumps to `~_Vector_base`, while the copies have it expanded in place. The one in 0x0064DD9A comes from the same source text with other size options.
- 0x00472033 loses its line in `descriptive_names.tsv` (`DESCRIPTIVE.tsv`, delete): the PDB name takes the place of the link-only stand-in.

**What stays open.** 0x0047200D keeps its landed name; its class is modelled by a cast on a foreign first argument, as at HEAD. 0x006AF1E0 (the call operator of IsTargettedAtThing) is with the other account and not touched.

**EXPECTED_MOVES (__NM__).** __MOVES__

**Tests.** The rows' landed tests, unchanged but for two that defined the old stand-in names: 0x004E366B and 0x0047200D have new texts that make the same checks through the real names. The one of 0x004E366B also checks the order of the elements.

**0x00963640** (`CAIStateGroup_VersusScorpionKing::IsRunnable`), the third caller of 0x0056D050, is on the shared headers now and keeps one body of its own from HEAD: `GetSubDef<CCreatureDef>` (home 0x00485815), a strong definition as at HEAD. The shared header would make it a pick-any copy beside landed rows that define it strongly.

**Local classes.** `logs/LOCAL_MODELS.tsv` lists every class model that a row of the kit writes itself: __LOCALCOUNT__. 

## Landing

- Queue subject: land: B_STRONG_35, message-event, inventory-item and thing-search callers use the shared templates, 28 rows
- Body: 28 rows, one add-only opt-in in engine/CMessageEventFilters.h, 3 PK_DEBT lines, 18 DIFFCOPY_REF lines, two tests rewritten for the real names. No order with other kits.
