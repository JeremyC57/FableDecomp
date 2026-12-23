# NE3_ITEM_TABLE_1: libpk's item and item-table root classes on one shared header, 31 rows

Built with `respell_batch.py prep / build --headers` (hand row edits: `logs/edits.patch`). It uses two tools that are on FullDecomp: number_symbol.py with class tables (ee50cccc1b), for the four number lines of 0x00C1FEA0 and 0x00C1FEF0, and the list of home_change.py with the four destructors (9994e25061).

**Problem.** The rows stood under stand-in names (`T`, `CVtable_012b3420`, the propagated `CLandscapeBackgroundPatch` and `CBaseIntelligentPointer`). Four different names were in use for one class table, three rows defined `??1T`, and 0x00C1FEA0 / 0x00C1FEF0 stored the two table addresses as typed-in numbers.

**Classes** (libpk/CItem.h, new opt-in FABLE_RETAIL_CITEM_TABLES).
- `CItem`, table 0x012B3420: 0x00C1EC60 GetName, 0x00C1ED80 destructor, 0x00C1ED90 deleting destructor.
- `CItemTable`, table 0x012B3444: 0x00C1EDB0 destructor, 0x00C1EDC0 and 0x00C1EDD0 (slots 1 and 2), 0x00C1EDE0 deleting destructor.
- `CSingleItemTable`, table 0x012B504C, complete: 0x00C1F540, 0x00C350F0, 0x00C35120, 0x00C35130, 0x00C35140, 0x00C35150, 0x00C35160, 0x00C35170, 0x00C35180, 0x00C35190.
- `CHashedItem`, table 0x012B3474: 0x00C1F690, 0x00C1F6A0, 0x00C1F6B0, 0x00C1F6C0, 0x00C1FEA0, 0x00C1FEB0.
- `CKeyedItem`, table 0x012B3498: 0x00C1F770, 0x00C1F780, 0x00C1F790, 0x00C1F7A0, 0x00C1FED0, 0x00C1FEF0.
- `CNamedItem`, table 0x012B3600: 0x00C202F0 destructor, with its unwind funclet 0x012129F0. It joined because its object still defined two of the retired names (gate step 3d); its deleting destructor 0x00C202D0 waits for ITEM_TABLE_2, its table needs 0x00C202A0 and 0x00C202B0.

**Compiler-generated destructors.** Owner, 2026-12-23, for exactly four addresses (EXTRA_RULES, "Four libpk item destructors by name"). The four classes declare no destructor; their rows and the rows that emit their class tables compile with /EHsc (CATALOG_EDITS.tsv, 7 lines), the flag their constructors already have. No novtable, no macro that hides a body. Ground per function:
- 0x00C202F0 ~CNamedItem: calls the string destructor first and then stores only the two root tables. A written-out body stores its own table 0x012B3600 before that (80 bytes, retail 74). This settles the form.
- 0x00C1FEA0 ~CHashedItem: stores only 0x012B3444 and 0x012B3420, not its own table 0x012B3474. This fits, it does not prove it: an optimized written-out body gives the same bytes.
- 0x00C1FEF0 ~CKeyedItem: the same, own table 0x012B3498. Fits, no proof.
- 0x00C1F540 ~CSingleItemTable: stores only 0x012B3444, not its own table 0x012B504C. Fits, no proof.
In addition the one source gives the deleting destructors 0x00C1FEB0, 0x00C1FED0 and 0x00C35190 with their call of the destructor, as in retail.

~CItem 0x00C1ED80 and ~CItemTable 0x00C1EDB0 stay written out in the class: their deleting destructors hold the store itself.

**Homes.** HOME_CHANGE.tsv holds the four (NODUPLICATES to ANY). A helper that is never called emits them; it has no inline_depth pragma, because the destructors of base and members have to be expanded. ~CItem and ~CItemTable are pick-any from the body in libpk/CItem.h (rule 3, shape (b)). Every copy in another object was compared with its home by comdat_cmp (bytes, relocations, selection), all identical:
- ~CItem: 7 objects of the kit.
- ~CItemTable: 10 objects of the kit, and the landed rows 0x00C34B80 and 0x00C34E60 outside it with their unwind rows 0x01214360, 0x01214380 and 0x01214388.
- ~CSingleItemTable: 8 objects of the kit. ~CHashedItem: 3. ~CKeyedItem: 1. ~CNamedItem: 1 (its funclet row).
No other landed row defines one of them, under the new names or the old ones (read from the orphan cache).

**Scaffolding.** The three derived deleting destructors need an object that writes the class table. The header has a constructor of its own type for that (CItemEmitVftable*, macro FABLE_RETAIL_CITEM_EMIT_VFTABLE), as engine/CScriptDef.h does: the real constructors are strong definitions elsewhere (0x00C35170 here, 0x00C1F640 and 0x00C1F720 with account B), and a second copy would stop the linker.

**Names.** libpk has no PDB and no RTTI; all names are descriptive (27 lines, 15 of them replace a generated name).
- GetMaxRowCount and GetMaxColumnCount are guesses: both return -1, no override (tables 0x012B4FBC, 0x012B4FEC, 0x012B501C, 0x012B504C looked at) and no caller was found.
- Slots 0 and 1 of the items have the same body and are read as the const and the plain overload of GetKey. That is a guess too.
- Seen, not changed: landed 0x005BEC40 `??0CItem@@QAE@JJPBUCPerItemData@@J@Z` is the game's class NInventory::CItem (Ego_r and FableWin) without its namespace. The CItem here is libpk's, another class.

**Names for account B** (its rows 0x00C1F640, 0x00C1F720, 0x00C20230 and their unwind funclets still use local classes):
`??1CItem@@UAE@XZ` 0x00C1ED80, `??1CItemTable@@UAE@XZ` 0x00C1EDB0, `??1CSingleItemTable@@UAE@XZ` 0x00C1F540, `??0CSingleItemTable@@QAE@XZ` 0x00C35170, `??1CHashedItem@@UAE@XZ` 0x00C1FEA0, `??1CKeyedItem@@UAE@XZ` 0x00C1FEF0; class tables `??_7CItem@@6B@`, `??_7CItemTable@@6B@`, `??_7CHashedItem@@6B@`, `??_7CKeyedItem@@6B@`, `??_7CSingleItemTable@@6B@`. All from libpk/CItem.h with FABLE_RETAIL_CITEM_TABLES.

**Class tables without RTTI** (gate step 6, run with the kit's name tables). 13 objects write a class table. 11 read GATE2 OK. 0x00C35170 and 0x00C35190 write ??_7CSingleItemTable, and no landed row has bound 0x012B504C yet, so vtgate2 says "only the kit binds it" and nothing else against them. They stand in VT_ACCEPT.tsv, as GEN_OPEN_1 did it for 0x012B93DC; the evidence is the store in the constructor (0x00C35172) and all 12 slots, read and equal (`logs/vtnortti_00c35170.txt`, `logs/vtnortti_00c35190.txt`). One table line is added by hand: ??_7CKeyedItem for 0x012B3498, landed as ??_7CVtable_012b3498.

**Tracker.** 29 moves. 0x00C35170 goes from split_fixable to split_unknown: account B's constructors 0x00C1F640 and 0x00C20230 still call it by two local names. Table 0x012B3498 goes from standin to split_unknown: B's 0x00C1F720 still calls it ??_7CVtable_012b3498. Both are open before and after; B's kit settles them. The unwind row 0x012129F0 takes the name of its parent (standin to agree_unverified). The other 26 moves end in agree_descriptive.

**Checks by hand.** All 30 bodies compared (the funclet stands in the object of 0x00C202F0) with Fable.exe (relocated words apart: equal, and each relocation names retail's address). The class tables 0x012B3420, 0x012B3444, 0x012B3474, 0x012B3498 and 0x012B504C, as the objects write them, have retail's function in every slot.

**Tests.** Before, 20 of the 31 tests only printed PASS and 11 tested a copy of the code. All 31 now run the row's own source. 53 wrong bodies were compiled (`logs/mutants.log`) and all 53 fail.

**Orphan rule of step 3d** (not in the pre-check), run with orphan_check.py on the tree with the kit applied: 0 orphans.

**Left.** The same classes in other rows (0x00C34870, 0x00C348F0, 0x00C34930, 0x00C34B80, 0x00C34E60 and the other table and item classes) keep their local models; they are ITEM_TABLE_2.

## Landing
- Queue subject: `land: libpk's item and item-table root classes stand on one shared header, 31 rows (NE3_ITEM_TABLE_1)`
- Body: `Link-first (NE4, kit NE3_ITEM_TABLE_1): CItem, CItemTable, CSingleItemTable, CHashedItem, CKeyedItem and ~CNamedItem in libpk/CItem.h, four destructors compiler-generated by the owner's decision of 2026-12-23; destructors, deleting destructors and slots under one set of names, and the two typed-in class-table addresses of 0x00C1FEA0 and 0x00C1FEF0 become the tables themselves. Built at dc5d55518e.`
