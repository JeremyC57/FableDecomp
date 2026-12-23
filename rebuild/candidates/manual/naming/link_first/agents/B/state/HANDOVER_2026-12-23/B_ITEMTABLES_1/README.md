# B_ITEMTABLES_1: the constructors of libpk's keyed items use the shared item classes; CMovie's deleting destructor gets its name

Account B link-first kit (B7). Built with `respell_batch.py prep / build` (hand row edits; `logs/B_ITEMTABLES_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at __BASE__. Gated at __GATED__.

**Problem.** The constructors 0x00C1F640, 0x00C1F720 and 0x00C20230 describe the item classes locally and call the one constructor 0x00C35170 of their table by two private names. 0x00C1F720 has the stand-in class name `CVtable_012b3498`, and with it the class table 0x012B3498. NE3_ITEM_TABLE_1 has landed the classes in libpk/CItem.h and left these rows to account B.

**Form.** The three rows use libpk/CItem.h with `FABLE_RETAIL_CITEM_TABLES`. No header is edited. Bytes stay retail's.

| Row | Change |
|---|---|
| 0x00C1F640 `CHashedItem(unsigned long)` | shared classes |
| 0x00C1F720 | `CVtable_012b3498(void*)` becomes `CKeyedItem(long)`; the class table 0x012B3498 becomes `CKeyedItem`'s |
| 0x00C20230 `CNamedItem(const CString&, unsigned long)` | shared classes; it expands the constructor of 0x00C1F640, as retail does |
| 0x012126E0 0x01212700 0x012129D0 0x012129D8 | unwinding rows of the three; sources unchanged. They call `~CItem` 0x00C1ED80 and `~CHashedItem` 0x00C1FEA0 by their landed names |
| 0x00548550 | thin row of 0x005482D0: `CMovie_scalar_deleting_destructor` becomes `??_GCMovie@NUISystem@@UAEPAXI@Z`, slot 0 of the class table 0x0124881C. Left over from B_MOVIE_1, whose NOHOME_BOOK.tsv line books this symbol |

This settles the two names that NE3_ITEM_TABLE_1 left open: 0x00C35170 has one name for all its landed callers of this group, and 0x012B3498 has one name.

**Names.** libpk has no PDB or RTTI: `CHashedItem`, `CKeyedItem` and `CNamedItem` are descriptive, the landed names of the classes; DESCRIPTIVE.tsv adds a line for each constructor. 0x00548550: Ego_d.pdb has `??_GCMovie@NUISystem@@UAEPAXI@Z`; Ego_r.pdb (0x005C2120) and FableWin.pdb (0x022725B0) have the `??_E` alias at the same place, behind the two thunks and slot 0.

**Homes.** Strong -> pick-any: 0x00C1F640, because 0x00C20230 holds a copy of it (IDENTICAL; at HEAD the copy stands beside a strong home already), and 0x00548550, now the compiler's own deleting destructor (its copies in the unit of 0x005482D0 are the only ones and are IDENTICAL).

## Copies
`logs/ALLCOPIES.txt`. The copies of landed homes in the three constructors are all IDENTICAL. 0x00548550 is a thin row, so its object is that of 0x005482D0: the copies of the CEnginePrimitiveHandle constructor (0x0041BE50, 0x005BB9E4) and destructor (0x0041C4A0) in it stand in the landed unit already, beside strong homes that a later kit of account B makes pick-any. __OUTSIDE__

**Tests.** All seven tests of the item rows compile the row's own source now. The old ones held a copy of the code; the ones of the unwinding rows too. They check the key at +4, that the table is built once at +8, the class table through three virtual calls, for the named item the copy of the name at +0x10, and that nothing behind the object is written. The unwinding code itself is not run: the harness compiles tests without `/EHsc`. 0x00548550's test is unchanged. `logs/kit_tests.log`.

**Left.** The factory 0x00C1EFC0 calls the three constructors by names of its own (`??0CFactoryProduct_10101`, `_10102`, `_10103`). It builds ten item classes, seven of them still without a name.

**EXPECTED_MOVES (__NM__).** __MOVES__

## Landing

- Queue subject: land: B_ITEMTABLES_1, the constructors of the keyed, hashed and named items use the shared item classes, and CMovie's deleting destructor has its PDB name, 8 rows
- Body: 4 rows and 4 unwinding rows, no header edit, seven tests that now run the rows' own source, three descriptive lines added. After B_MOVIE_1.
