# NE3_ITEM_LISTS_1: the two item lists of libpk, their keyed bases, their dispatcher and visitors work on one item class, CItem

Built at 5181238fad with `respell_batch.py prep / build --headers` (row and header edits: `logs/edits.patch`; the tests stand in the stage). Names and class models only; no function byte changes and no behaviour change is known.

**One class had several names.**
- CListItem, the item of these lists, is CItem of libpk/CItem.h, and CClaimSource, what its slot 5 answers, is CItemTable. SetHandler(this) is Detach(dispatcher); Notify(1) is the deleting destructor.
- CItemDispatcher was also CCombatAbilityStrafeDef_00c0a6d0 (its constructor 0x00C0A6D0), CNavButton_00c10320 (its destructor 0x00C10320), CMemberHandler_00c08940 (its member 0x00C104F0), CSteeringList, CPart3c_00c09380, CNavButton_00c0ece0 and CNavButton_00c0edf0 (members in five callers).
- 0x00C0A450, a deleting destructor of one of the lists, stood as a function of CLandscapeBackgroundPatch, a class of the landscape engine. 0x00C09DC0 was the shared stand-in ?VecDel@T@@QAEPAXI@Z, 0x00C098C0 and 0x00C09B60 were ??1T@@QAE@XZ.

**Evidence.**
- 0x00C0A6D0, 0x00C10320, 0x00C10400 and 0x00C104F0 match retail byte for byte on the shared classes alone, with a plain `delete item`; no novtable class and no model of their own is left. The dispatcher's destructor hands its own address to slot 7 of the item, which is Detach(CItemDispatcher*) in all item classes, and those take the item out of the list at +0 or at +0x10 of it.
- The class has no table: neither the constructor nor the destructor stores one. The two lists are members.
- The bank: 0x00C08940 hands one pointer to CSoundEventManager::ReleaseBank 0x00C12140 and to 0x00C104F0, whose visitors look each item's table through for it.

**Lists** (libpk/CItem.h, opt-in FABLE_RETAIL_CITEM_LISTS; libpk/CItemList.h only sets it now)
- table 0x012B1C40 CItemKeyList (was CVtable_012b1c40), sorted by CItem::GetKey, slot 0 of the item; keyed base 0x012B1D50
- table 0x012B1B78 CItemList, sorted by CItem::GetHash, slot 1; keyed base 0x012B1D98
- both over PKCTRList<CItem>, table 0x012B1BC0

**GetKey and GetHash, a correction.** Kits NE3_ITEM_TABLE_1 and NE3_ITEM_SLOTS_1 read slots 0 and 1 of the item classes as two overloads of GetKey, marked as a best guess. The two lists take them as two different getters through the compiler's vcall thunk (??_9@$BA@AE and ??_9@$B3AE), and their comparators work on unsigned long. So slot 0 is GetKey() const and slot 1 GetHash() const, both `const unsigned long&`: 16 rows, their DESCRIPTIVE lines replaced.

**Destructors.** All are written out in the headers. CCollectFreeMatchesA and B had none until now (same bytes). For the keyed list between PKCTRList and the two lists, retail's bytes do not tell whether its author wrote one: 0x00C098C0, 0x00C0A4F0, 0x00C09B70, 0x00C10320 and 0x00C0A6D0 come out equal to retail with `virtual ~PKCTRKeyedList() { }` and with none declared (both compiled). So it is written out here, behind FABLE_RETAIL_PKCTRKEYEDLIST_DTOR_INLINE; the landed units over CSegment keep their text. The lists' own destructors are written out in retail too: 0x00C09B70 and 0x00C09F30 store their own table first, which VC7.1's implicit destructor does not.

**HOME_CHANGE.tsv.** Three rows go from a strong home to pick-any, by the rule for inline functions of a shared header with a harness home; 0x00C09B70 is the fourth and was allowed before. Retail has all of them inline in other functions, and those units emit the same copies, equal to retail:
- 0x00C0A610 ??0CItemList: inline in 0x00C0A6D0, 0x00C10400 and 0x00C104F0
- 0x00C0A5C0 ??0CItemKeyList: inline in 0x00C0A6D0 and 0x00C104F0
- 0x00C09F30 ??1CItemKeyList: inline in 0x00C10320 and 0x00C104F0; the unwind funclets jump to it
- 0x00C09B70 ??1CItemList: inline in 0x00C10320, 0x00C10400 and 0x00C104F0; the unwind funclets jump to it

**Other selection changes.** Ten more rows go from NODUPLICATES to ANY and are not in HOME_CHANGE.tsv, because home_change.py does not name them: 0x00C098C0, 0x00C09B60, 0x00C09C90, 0x00C09D00, 0x00C09F80, 0x00C09FF0, 0x00C0A4B0 and 0x00C0A4F0 are members of the class template PKCTRKeyedList, 0x00C09DC0 and 0x00C0A450 are the deleting destructors of the two lists. The new-self check read every copy: 408 identical pick-any copies, 0 debt.

**Units.** 0x00C0A610 holds the five functions of CItemList and its keyed base, 0x00C0A5C0 those of CItemKeyList; the other eight are Option S thin rows. Six rows get `/EHsc` (CATALOG_EDITS.tsv): with it the deleting destructors call the destructor, as retail does.

**Tables as emitted.** The units of 0x00C0A6D0, 0x00C10320, 0x00C10400 and 0x00C104F0 emit seven tables of the family, 0x012B1AB0, 0x012B1B78, 0x012B1BC0, 0x012B1C40, 0x012B1D50, 0x012B1D98 and those of the visitors. Every entry of the six list tables names the landed function at that address (18 slots; compared entry by entry with Fable.exe).
Outside the kit the tables of two landed rows change with the two getters: 0x00C1FEB0 emits CHashedItem's (0x012B3474) and 0x00C1FED0 CKeyedItem's (0x012B3498). Slots 0 and 1 of both now name 0x00C1F690 / 0x00C1F6A0 and 0x00C1F770 / 0x00C1F780, by the leaf those rows have; the other slots are as at HEAD.

**One old name for two functions** (LEAFEQ_SITE.tsv). 0x00C0A6D0, 0x00C10320 and 0x00C104F0 each have two lists, and their old models had one name for the destructors of both keyed bases. Retail has two functions: 0x00C098C0 for the hash list and 0x00C09B60 for the key list. The rename map keeps 0x00C098C0 for the old name; the jumps to 0x00C09B60 are named place by place. Every unwind funclet row of a parent needs the lines, because the funclets of one parent are compared together: 0x01210DC0, 0x01210DC8, 0x01210DD0 (parent 0x00C0A6D0), 0x0121135D, 0x01211365, 0x01211370, 0x01211378 (0x00C10320), 0x012113B4, 0x012113BC, 0x012113C4, 0x012113CC, 0x012113D4, 0x012113DC, 0x012113E4 and 0x012113EC (0x00C104F0).

**Names.** libpk has no PDB or RTTI: descriptive, DESCRIPTIVE.tsv. New ones: CItemKeyList, CItem::GetHash, CItem::ReleaseBank, CItem::Contains, CItemDispatcher::ReleaseBank.

**Tests.** 52 tests run the rows' own code now, with one small container and one test item; before, 18 only printed PASS and most others were models. 109 wrong bodies were tried and none passes (logs/mutants.log). The 23 unwind funclets run their parent's test.

**Small edits outside.** 0x00C200D0 declares the two getters of its local item class by their new names and types; the tests of 0x00C202F0, 0x00C1ED80, 0x00C1ED90, 0x00C1FEA0, 0x00C1FEF0, 0x00C1FEB0, 0x00C1FED0 and 0x012129F0 define them so. Same bytes, same checks.

**Removed.** The opt-out FABLE_RETAIL_LIBPK_CONTAINER_INTERFACE_ONLY of NE3_MORPHABLE_1: its four users have the shared classes now.

**Left open.** 0x00C0ECE0 / 0x00C0EDF0 are CStreamSoundBank's destructor and constructor and 0x00C08940 is a member of CSoundSystem, still under address names. CNamedSet of libpk/CBankProcessor.h is CItemDispatcher and CEventTriggerRef is CItemAction. Rows 0x00C10140, 0x00C1EE60 and the Attach and Detach rows still use the older model of the dispatcher in libpk/CItem.h, which gives the same calls.

**Class tables without type information** (gate step 6, with the kit's name tables). TABLE_CHANGES.tsv has three table names that respell_batch.py does not add by itself: the adapter's 0x012B1C88 and the two keyed bases, 0x012B1D50 and 0x012B1D98. No row bound the last two before (their constructors 0x00C0A490 and 0x00C0A4D0 have no row yet), so vtgate2 says "only the kit binds it" and nothing else against 32 rows. They stand in VT_ACCEPT.tsv, as in NE3_ITEM_TABLE_1 and B_SALREVERB_1; the evidence is the store in the two constructors (0x00C0A499, 0x00C0A4D9), the next table's start after 18 slots, and all 18 slots read and equal (`logs/vtnortti_<row>.txt`). From the next kit on the two names are landed.

**Tracker.** 46 lines (two of them new: the tables 0x012B1D50 and 0x012B1D98 enter as agree_unverified, like 0x012B1BC0). 44 names move (EXPECTED_MOVES.tsv): 9 rows of the two lists, the dispatcher and the action, their two class tables 0x012B1B78 and 0x012B1C40 among them, from split_unknown to agree_descriptive (one address had two or more names); 23 shared stand-ins, 17 of them unwind funclets, get the name of their class or parent; 4 generated link-only names, 2 more rows and 6 unwind funclets become agree_descriptive or agree_std. The constructor 0x00C09DE0 keeps the tracker's label for every PKCTRList constructor (standin) although its self is a real one.

## Landing
- Queue subject: `land: libpk's two item lists, their dispatcher and visitors work on one item class, CItem, 90 rows (NE3_ITEM_LISTS_1)`
- Body: `The item had two class names and the dispatcher seven. Slots 0 and 1 of the item are GetKey and GetHash, the getters the two lists sort by.`
