# NE3_ITEM_TABLE_1: libpk's item and item-table root classes on one shared header, 31 rows

Built with `respell_batch.py prep / build --headers` (hand row edits: `logs/edits.patch`). **Needs `class_table.patch`** (tool patch, handed over separately): its first use, for the four number lines of 0x00C1FEA0 and 0x00C1FEF0.

**Problem.** The rows stood under stand-in names (`T`, `CVtable_012b3420`, the propagated `CLandscapeBackgroundPatch` and `CBaseIntelligentPointer`). Four different names were in use for one class table, three rows defined `??1T`, and 0x00C1FEA0 / 0x00C1FEF0 stored the two table addresses as typed-in numbers.

**Classes** (libpk/CItem.h, new opt-in FABLE_RETAIL_CITEM_TABLES).
- `CItem`, table 0x012B3420: 0x00C1EC60 GetName, 0x00C1ED80 destructor, 0x00C1ED90 deleting destructor.
- `CItemTable`, table 0x012B3444: 0x00C1EDB0 destructor, 0x00C1EDC0 and 0x00C1EDD0 (slots 1 and 2), 0x00C1EDE0 deleting destructor.
- `CSingleItemTable`, table 0x012B504C, complete: 0x00C1F540, 0x00C350F0, 0x00C35120, 0x00C35130, 0x00C35140, 0x00C35150, 0x00C35160, 0x00C35170, 0x00C35180, 0x00C35190.
- `CHashedItem`, table 0x012B3474: 0x00C1F690, 0x00C1F6A0, 0x00C1F6B0, 0x00C1F6C0, 0x00C1FEA0, 0x00C1FEB0.
- `CKeyedItem`, table 0x012B3498: 0x00C1F770, 0x00C1F780, 0x00C1F790, 0x00C1F7A0, 0x00C1FED0, 0x00C1FEF0.
- `CNamedItem`, table 0x012B3600: 0x00C202F0 destructor, with its unwind funclet 0x012129F0. It joined because its object still defined two of the retired names (gate step 3d); its deleting destructor 0x00C202D0 waits for ITEM_TABLE_2, its table needs 0x00C202A0 and 0x00C202B0.

**The destructors.** The deleting destructors of the two root classes hold the store of the destructor; those of the derived classes call it. So the root bodies stand in the class, and the derived ones behind FABLE_RETAIL_CITEM_DTOR_BODIES, which the deleting-destructor rows do not define. 0x00C1FEA0 expands ~CSingleItemTable for its member, and 0x00C202F0 expands ~CHashedItem, so those bodies were in sight in retail.
0x00C202F0 keeps the novtable it had at HEAD (own macro, FABLE_RETAIL_CNAMEDITEM_NOVTABLE): a written-out destructor stores the class's own table first, retail's does not.

**Rule 3 home change.** Homes, shape (b), the inline body in the guarded opt-in of libpk/CItem.h, emitted through a helper that is never called:
- 0x00C1ED80 ~CItem, 0x00C1EDB0 ~CItemTable, 0x00C1F540 ~CSingleItemTable;
- 0x00C1FEA0 ~CHashedItem: ~CNamedItem 0x00C202F0 expands it and its funclet 0x012129F0 calls it;
- 0x00C1FEF0 ~CKeyedItem: no code expands it. Every place in Fable.exe that stores the item root table was looked at; only 0x00C1FEA0, 0x00C1FEF0 and 0x00C202F0 store both root tables in line. The ground is the form of its sibling ~CHashedItem and nothing else.
Copies retired: none. Every copy in another object was compared with its home:
COPIES

**Scaffolding.** The three derived deleting destructors need an object that writes the class table. The header has a constructor of its own type for that (CItemEmitVftable*, macro FABLE_RETAIL_CITEM_EMIT_VFTABLE), as engine/CScriptDef.h does: the real constructors are strong definitions elsewhere (0x00C35170 here, 0x00C1F640 and 0x00C1F720 with account B), and a second copy would stop the linker.

**Names.** libpk has no PDB and no RTTI; all names are descriptive (27 lines, 15 of them replace a generated name).
- GetMaxRowCount and GetMaxColumnCount are guesses: both return -1, no override (tables 0x012B4FBC, 0x012B4FEC, 0x012B501C, 0x012B504C looked at) and no caller was found.
- Slots 0 and 1 of the items have the same body and are read as the const and the plain overload of GetKey. That is a guess too.
- Seen, not changed: landed 0x005BEC40 `??0CItem@@QAE@JJPBUCPerItemData@@J@Z` is the game's class NInventory::CItem (Ego_r and FableWin) without its namespace. The CItem here is libpk's, another class.

**Names for account B** (its rows 0x00C1F640, 0x00C1F720, 0x00C20230 and their unwind funclets still use local classes; it does not define the two macros of the destructors):
`??1CItem@@UAE@XZ` 0x00C1ED80, `??1CItemTable@@UAE@XZ` 0x00C1EDB0, `??1CSingleItemTable@@UAE@XZ` 0x00C1F540, `??0CSingleItemTable@@QAE@XZ` 0x00C35170, `??1CHashedItem@@UAE@XZ` 0x00C1FEA0, `??1CKeyedItem@@UAE@XZ` 0x00C1FEF0; class tables `??_7CItem@@6B@`, `??_7CItemTable@@6B@`, `??_7CHashedItem@@6B@`, `??_7CKeyedItem@@6B@`, `??_7CSingleItemTable@@6B@`. All from libpk/CItem.h with FABLE_RETAIL_CITEM_TABLES.

**Class tables without RTTI** (gate step 6, run with the kit's name tables). 11 objects write a class table. 9 read GATE2 OK. 0x00C35170 and 0x00C35190 write ??_7CSingleItemTable, and no landed row has bound 0x012B504C yet, so vtgate2 says "only the kit binds it" and nothing else against them. They stand in VT_ACCEPT.tsv, as GEN_OPEN_1 did it for 0x012B93DC; the evidence is the store in the constructor (0x00C35172) and all 12 slots, read and equal (`logs/vtnortti_00c35170.txt`, `logs/vtnortti_00c35190.txt`). One table line is added by hand: ??_7CKeyedItem for 0x012B3498, landed as ??_7CVtable_012b3498.

**Tracker.** 28 moves. 0x00C35170 goes from split_fixable to split_unknown: account B's constructors 0x00C1F640 and 0x00C20230 still call it by two local names. Table 0x012B3498 goes from standin to split_unknown: B's 0x00C1F720 still calls it ??_7CVtable_012b3498. Both are open before and after; B's kit settles them. The other 26 moves end in agree_descriptive.

**Checks by hand.** All 30 bodies compared (the funclet stands in the object of 0x00C202F0) with Fable.exe (relocated words apart: equal, and each relocation names retail's address). The class tables 0x012B3420, 0x012B3444, 0x012B3474, 0x012B3498 and 0x012B504C, as the objects write them, have retail's function in every slot.

**Tests.** Before, 20 of the 31 tests only printed PASS and 11 tested a copy of the code. All 31 now run the row's own source. 50 wrong bodies were compiled (`logs/mutants.log`) and all 50 fail.

**Two checks the pre-check does not have.** Orphan rule of step 3d, read from the orphan cache: 0 orphans. shared_header_redefinitions on every staged source: no local class with a shared header.

**Left.** The same classes in other rows (0x00C34870, 0x00C348F0, 0x00C34930, 0x00C34B80, 0x00C34E60 and the other table and item classes) keep their local models; they are ITEM_TABLE_2.

## Landing
- Queue subject: `land: libpk's item and item-table root classes stand on one shared header, 31 rows (NE3_ITEM_TABLE_1)`
- Body: `Link-first (NE4, kit NE3_ITEM_TABLE_1): CItem, CItemTable, CSingleItemTable, CHashedItem, CKeyedItem and ~CNamedItem in libpk/CItem.h; destructors, deleting destructors and slots under one set of names, and the two typed-in class-table addresses of 0x00C1FEA0 and 0x00C1FEF0 become the tables themselves (class_table.patch). Built at BASE.`
