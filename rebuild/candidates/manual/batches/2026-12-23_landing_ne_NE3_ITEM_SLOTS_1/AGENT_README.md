# NE3_ITEM_SLOTS_1: the short table functions of libpk's other nine item classes have their names, 51 rows

Built at 95ac375eaa with `respell_batch.py prep / build --headers` (hand row edits: `logs/edits.patch`).

**Problem.** libpk has twelve item classes: three kinds of key (long id, name hash, name) times four table classes. Three of them stand in libpk/CItem.h since NE3_ITEM_TABLE_1. The short functions in the class tables of the other nine were 30 generated stand-ins (`T::GetMemberAddress_...`, `T::GetIntMember_...`, each on a local struct) and 21 functions of classes named after an address.

**Classes** (libpk/CItem.h, new opt-in FABLE_RETAIL_CITEM_ITEM_CLASSES):

| key | one row (CSingleRowTable) | list (CEntryList) | rows of entries (CRowTable) |
|---|---|---|---|
| long id | CKeyedRowItem 0x012B34BC | CKeyedListItem 0x012B34E0 | CKeyedTableItem 0x012B3504 |
| name hash | CHashedRowItem 0x012B3528 | CHashedListItem 0x012B354C | CHashedTableItem 0x012B3570 |
| name | CNamedRowItem 0x012B3594 | CNamedListItem 0x012B35B8 | CNamedTableItem 0x012B35DC |

A named class derives from the hashed class with the same table. The six classes of the first two lines have seven rows each: GetKey twice (slots 0 and 1), Validate (3), GetKeyType (4), GetTable (5), Attach (6), Detach (7). The named ones have three each: GetName (2), Validate (3), GetKeyType (4); their other slots point to the functions of the hashed class.

**Evidence.** All nine class tables were read from Fable.exe. Every slot holds the row's address, and every body is the one its slot asks for. The table class of each item comes from the constructor its own constructor calls.

**Not in this kit.** The constructors, destructors, deleting destructors and unwind funclets of the nine classes, and the class tables' own names, stay as they are. They wait for a decision on the nine destructors. The header declares no destructor for these classes and says so. The old class spellings in libpk/CItem.h stand in an `#ifndef` of the new opt-in: no row uses them now, but taking them out changes the text that some 80 other rows compile, so they go with the constructors' kit.

**Names.** libpk has no PDB or RTTI: all 51 are descriptive (DESCRIPTIVE.tsv), 30 of them replace a generated name. That slot 0 is the const GetKey and slot 1 the plain one is a guess, as in CHashedItem; the bodies are the same.

**Tests.** 30 of the 51 tests only printed PASS and 21 ran a copy of the code. All 51 now run the row's own code. 156 wrong bodies were compiled; all fail (logs/mutants.log).

**Tracker.** 51 moves to agree_descriptive: 30 from generated_linkonly, 21 from standin.

## Landing
- Queue subject: `land: the short table functions of libpk's other nine item classes have their names, 51 rows (NE3_ITEM_SLOTS_1)`
- Body: `Keys, key kind, table, name, Validate, Attach and Detach of the items over CSingleRowTable, CEntryList and CRowTable stand on libpk/CItem.h; 30 generated names are gone. Constructors and destructors of these classes are not touched.`
