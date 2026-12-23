# NE3_ITEM_TABLE_2: libpk's three item-table classes and their row class on one shared header, 45 rows

Built with `respell_batch.py prep / build --headers` (hand row edits: `logs/edits.patch`). Built at ced7621ab8. Needs NE3_ITEM_TABLE_1 (landed as 3b2748c4d1).

**Problem.** The rows stood under stand-in and propagated names (`T`, `CProfile`, `CPlaybackEntry`, `CLandscapeBackgroundPatch`, `CVtable_012b4fbc`, `CShuffleBag_00c42a70`, ...). One address was called under up to four different names (0x00C42AD0, 0x00C42AC0), and two class tables of three had two names each.

**Classes** (libpk/CItem.h, new opt-in FABLE_RETAIL_CITEM_TABLE_CLASSES).
- `CTableRow`, no class table, 12 bytes: 0x00C42A60 constructor, 0x00C42A70 PickNext, 0x00C42AB0 GetAt, 0x00C42AC0 GetCount, 0x00C42AD0 destructor, 0x00C42B50 Add, 0x00C42B80 RemoveAt, 0x00C34CD0 deleting helper.
- `CSingleRowTable`, table 0x012B4FBC: 0x00C349C0, 0x00C34A10, 0x00C34A40, 0x00C34A50, 0x00C34A70, 0x00C34A80, 0x00C34A90, 0x00C34AA0, 0x00C34AF0, 0x00C34B00.
- `CEntryList`, table 0x012B4FEC: 0x00C34B20, 0x00C34B30, 0x00C34B50, 0x00C34B60, 0x00C34B70, 0x00C34B80, 0x00C34C40, 0x00C34C80, 0x00C34CA0, 0x00C34CB0.
- `CRowTable`, table 0x012B501C: 0x00C34DD0, 0x00C34DF0, 0x00C34E10, 0x00C34E20, 0x00C34E40, 0x00C34E60, 0x00C34F30, 0x00C34FF0, 0x00C35040, 0x00C350D0.
- `CPtrArray<CTableRow*>`, the array of rows of CRowTable: 0x00C34D00 destructor, 0x00C34D40 Grow, 0x00C35050 Add, 0x00C35080 Remove. The element was `CPlaybackEntry` before.
- `CItemTable`: 0x00C34870 CopyFrom, 0x00C348F0 Validate, 0x00C34930 Find now stand on the shared class.
Six unwind rows go with their parents: 0x01214330, 0x01214342, 0x01214360, 0x01214380, 0x01214388, 0x0121439D.

**Eight caller rows** (0x00C1F550, 0x00C1F7E0, 0x00C1F8A0, 0x00C1F960, 0x00C1FB00, 0x00C1FBE0, 0x00C1FF20, 0x00C200D0): item constructors and destructors that called the constructors and the destructor of the table classes under the retired names. Their table member now comes from libpk/CItem.h; without that their calls would find no home (gate step 3b). In 0x00C200D0 the local `CBase` is the item root CItem now; the name CBase belongs to 0x0099A2E0. The other names and item classes stay as at HEAD, so their class tables have the verdict they have at HEAD (gate step 6 compares with it). ITEM_TABLE_3 brings the item classes. Until then FABLE_RETAIL_CITEM_TABLES_ONLY ends the header after the table classes for these rows.

**Destructors.** All are written out. 0x00C349C0, 0x00C34B80 and 0x00C34E60 store their own class table first, as a written-out body does. No row uses the four-address exception of the owner.

**Entry arrays.** The arrays of entries keep the landed element type `CBlendEntry*` (0x00C1E640 Grow, 0x00C1E900 Remove) and the table rows cast. Retail folded nothing here: these are the addresses the rows call. The body of `CPtrArray::Remove` is a new opt-in (FABLE_RETAIL_CPTRARRAY_REMOVE), because three destructors expand it while the other callers call it.

**Scaffolding.** The three deleting destructors need an object that writes the class table; they use the header's constructor of its own type (CItemEmitVftable*), as in ITEM_TABLE_1.

**Tests.** 51 tests are new: each includes its row's source and runs it against recording stand-ins of the callees (order, arguments, object address). 145 wrong bodies were tried against them, all fail (logs/mutants.log).

**Names.** libpk has no PDB and no RTTI; all names are descriptive (32 lines, 11 of them replace an earlier name).

**Orphan rule of step 3d** (not in the pre-check), run with orphan_check.py on the tree with the kit applied: 0 orphans.

**Tracker.** 32 moves (EXPECTED_MOVES.tsv). The three constructors 0x00C34AA0, 0x00C34B30 and 0x00C34DD0 stay split: rows of ITEM_TABLE_3 (0x00C1FA20 and others) call them under older names that never had a home.

## Landing
- Queue subject: `land: libpk's three item-table classes and their row class stand on one shared header, 45 rows (NE3_ITEM_TABLE_2)`
- Body: `CSingleRowTable, CEntryList, CRowTable, the row CTableRow and the array of rows use libpk/CItem.h, and so do the table members of eight item constructors and destructors; six unwind rows follow their parents, 51 behaviour tests run the rows' own code. Names are descriptive.`
