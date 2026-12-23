# NE3_CONTAINERS_1: libpk's red-black tree and sorted array each have one class name in all their table slots; the tree's rotations and fix-ups are one unit

Built at 4e8b8375c9 with `respell_batch.py prep / build --headers` (hand row edits: `logs/edits.patch`). Names and class models only; no function byte changes and no behaviour change is known.

**It closes B's group PKCTR_ROTATE** (0x00C18A80 and 0x00C18AD0, released to this kit). B wants the landing commit.

**Names that meant two functions, or none, until now**
- 0x00C32B80, the array's Reserve, stood as CUserProfileManager::CaptureBackBufferForUIBackgroundIfNonExistant. That is 0x004075B0.
- 0x00C32BA0, the array's constructor, stood as a constructor of CActionParamString, a class of the user interface.
- RotateLeft and RotateRight had four bodies each in the tree: their own rows and a copy in each of the two fix-ups, under three class names.
- PKCTRMorphable::MorphToTree 0x00C17BE0 called the tree's constructor as ??0PKCTRRedblackTree@@QAE@PAVPKCTRAllocator@@@Z, which nothing defines. The constructor's own row had a third name.
- The table 0x012B2DB0 of the container interface had a second name in 0x00C32BF0.

**The tree, libpk/PKCTRRedblackTree.h, 19 functions.** Table 0x012B2F0C: slots 0, 1, 3, 4, 7 to 13 get the header's names; 2, 5, 6 and 14 had them. Its helpers InsertFixup, VisitInOrder, FindNth and CountNodes and its constructor 0x00C194F0 get the class too. The opt-in FABLE_RETAIL_PKCTRREDBLACKTREE_MEMBERS declares the helpers and the node allocator PKCTRAllocator, and calls the field at +0x24 LastFound: Find and FindByKey store the node of the hit there, Remove looks there first. Without the opt-in the header's text is as before (`Count`), so no other includer changes; the size asserts keep their old names (FABLE_STATIC_ASSERT_AT).

**One unit.** RotateLeft 0x00C18A80, RotateRight 0x00C18AD0, InsertFixup 0x00C18B20 and DeleteFixup 0x00C18C00 are neighbours in retail, and the fix-ups only match when the compiler has seen the rotations. The source of 0x00C18A80 holds all four now and the other three are Option S thin rows of it (no home change: all four stay strong).

**The array, libpk/PKCTRArray.h, 8 functions.** Table 0x012B4E80: slots 0, 1, 2, 4, 10 and 14 get the header's names; the other nine had them. The constructor 0x00C32BA0 and the destructor 0x00C32BF0 get the class. 0x00C32F10, slot 14, is the compiler's deleting destructor and an Option S thin row of 0x00C32BF0 (no home change: the compiler always emits a deleting destructor pick-any), with that unit's flag `/EHsc` (CATALOG_EDITS.tsv).

**Tables as emitted.** Compared entry by entry with Fable.exe, and every entry names the landed function at that address: 0x012B2F0C (15 slots) and the allocator's 0x012B2F60 (2) from the unit of 0x00C194F0, 0x012B4E80 (15) from those of 0x00C32BA0 and 0x00C32BF0, 0x012B2DB0 (15) from that of 0x00C32BF0.

**Names.** libpk has no PDB or RTTI, so the names are descriptive (DESCRIPTIVE.tsv). The class names come from the source files the functions log (`.\PKCTRRedblackTree.cpp`, `.\PKCTRArray.cpp`), the slot names from the container interface.

**Tests.** 13 tests run the rows' own code now; nine of them only printed PASS before. 53 wrong bodies were tried and none passes (logs/mutants.log). The other tests are models of the same algorithms and are unchanged.

**Old names.** RESIDUAL_OK.tsv: the two user interface names stay where they mean the user interface's own functions.

**Left open.** The two search helpers of the array, 0x00C32160 and 0x00C32220, and 0x00C32CD0 are B's.

**Tracker.** 37 names move (EXPECTED_MOVES.tsv): 28 to agree_descriptive, 6 unwind funclets to agree_std and the 2 of the tree's constructor to agree_unverified, 1 table to standin. 0x00C194F0, the tree's constructor, has its class name and stays `split_unknown`: 14 constructors outside this kit still call it by model names (CNode_*, CMember_00c194f0, CDiceRuleSet, CTreeHeader); they are the next kits. The table 0x012B2DB0 has one spelling now, ??_7PKCContainer_00c17b70@@6B@, an address name because nothing in retail names that class, so it moves to `standin`.

## Landing
- Queue subject: `land: libpk's red-black tree and sorted array have one class name each in all their table slots, 28 rows (NE3_CONTAINERS_1)`
- Body: `Two of the functions stood under names of user interface classes, the tree's rotations had four bodies under three class names, and one caller used a constructor name that nothing defines. Closes B's group PKCTR_ROTATE.`
