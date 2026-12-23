# NE3_VALIDATE_ITEMS_1: 0x00C102B0 is the item dispatcher's walk over its items that lets each check itself, with its two visitors

Built at fe9a3814dc with `respell_batch.py prep / build --headers` (hand row edits: `logs/edits.patch`). Names and class models only; no function byte changes and no behaviour change is known. Nothing in Fable.exe calls or lists 0x00C102B0.

**0x00C102B0** stood as CClickable::OnRightUnclicked, a label propagated from a user interface class. It is libpk code: it stands between CItemDispatcher::Find 0x00C101D0 and CItemDispatcher::RunAllItems 0x00C10400, `this` has a list at +0x00 and another at +0x10 as that class has (libpk/CItem.h), and it passes one stack visitor to slot 10 (ForEach) of each. Both visitors call slot 3 of the item, which is Validate in the item classes. New name: CItemDispatcher::ValidateAllItems.

**The two visitors** (engine/CItemVisitor.h, beside their three sisters) are CValidateKeyedItems, vtable 0x012B262C, for the dispatcher's own list, and CValidateHashedItems, vtable 0x012B2634, for the name-hash index. Their functions were stand-ins:
- 0x00C10790 and 0x00C107C0, Visit: were free functions CallSlot3_...
- 0x00C107A0 and 0x00C107D0, the destructors: were of a class T
- 0x00C107E0 and 0x00C10800, the scalar deleting destructors: were of a CLandscapeBackgroundPatch stand-in
The last four are thin rows of 0x00C102B0, whose unit emits them pick-any. That takes `/EHsc` for those rows, the flags of the unit (CATALOG_EDITS.tsv).

**Destructors.** Both new ones are written out in the class. CCollectAllItems's, 0x00C10770, was implicit and is written out too (one line in engine/CItemVisitor.h); its bytes and those of 0x00C10400, which builds that visitor, stay the same. The compiler renumbers local labels in 0x00C10400's object, so that row and its four unwind funclets (0x0121138A, 0x01211392, 0x0121139A, 0x012113A2) are in the kit without an edit. The nine other rows that include engine/CItemVisitor.h (0x00C10150, 0x00C10190, 0x00C10720, 0x00C10730, 0x00C10740, 0x00C10760, 0x00C10820, 0x00C10840, 0x00C10860) are too; their objects are equal to those at HEAD.

**Headers.** The two new visitors stand behind the opt-in FABLE_RETAIL_CITEMVISITOR_VALIDATE and the function's declaration in libpk/CItem.h behind FABLE_RETAIL_CITEMDISPATCHER_VALIDATEALLITEMS, so no other row's object changes.

**Names.** libpk has no PDB or RTTI, so the seven names are descriptive (DESCRIPTIVE.tsv). None of them, and no name with "ItemDispatcher", is in the name lists of Ego_r, FableWin and Ego_d or in Fable.exe as text.

**Tests.** The tests of the ten edited rows run the rows' own code. 18 wrong bodies of 0x00C102B0 and of the two Visit functions were tried and none passes (logs/mutants.log). The tests of the two unwind funclets run their parent, as before.

**Old name.** RESIDUAL_OK.tsv: the text OnRightUnclicked stays in other files, where it means NUISystem::CClickable::OnRightUnclicked 0x0055AD30 and its overrides, a different function with a proven name.

**Tracker.** Eleven moves: to agree_descriptive 0x00C102B0 (from agree_unverified), the two Visit functions, the two scalar deleting destructors and the two class tables (from standin) and the two destructors (from split_unknown); to agree_std the unwind funclets 0x01211343 and 0x0121134B (from agree_unverified).

## Landing
- Queue subject: `land: the item dispatcher's function that validates every item, and its two visitors, have their names (NE3_VALIDATE_ITEMS_1)`
- Body: `0x00C102B0 stood under a user interface name; its visitors' functions were stand-ins. The destructors of these visitors and of CCollectAllItems are written out in engine/CItemVisitor.h.`
