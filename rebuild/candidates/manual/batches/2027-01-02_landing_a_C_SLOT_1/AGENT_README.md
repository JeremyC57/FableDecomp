# C_SLOT_1: one wrong class table, 77 made-up slot names, three functions with a wrong name, six wrong Leaf lines

Twelve rows. In six of them the code changes, in the other six only a comment line. The builder proves them on aa7982b162, together with 207 rows that read one of the three changed headers. No compiler flag changes. The name tables get three new lines, one for each new own name. The builder also wrote one comment line into 45 of the 207 rows: the flags that the catalog has already (43 thin rows), or the Leaf line that was missing (0x00B9CE10, 0x00BCF430). The Leaf line of 0x008D23C0 had the right name already; now its code has it too.

## The fault that calls wrong code

- **0x006FAA90 NAnimationEvents::InitialiseManagers** had a local class CManager with `virtual ~CManager()` as its only virtual function. The table 0x01264974 in its object therefore led to the deleting destructor in slot 0.
- Fable.exe has GetEvents 0x006F9BB0 there. CManager has no virtual destructor.
- This row makes both managers of the game, so every call through slot 0 would have destroyed the manager: 0x00858A20 and 0x00859A70 call it (GetEvents through the manager).
- Now the row uses the shared class engine/NAnimationEvents_CManager.h. The test runs the object, reads slot 0 and makes one call through the table.

## Names

| Row | Before | Now |
|---|---|---|
| 0x0089A510, 0x0089A880 | local CScriptThing with v01..v77 and IsSameThing | shared engine/CScriptThing.h. The table 0x01238C8C has the same addresses as before. Each of the 78 names is the landed name of the address that Fable.exe has in that slot; slot 78 is IsEqualTo |
| 0x00A243B0, 0x009FD910 | third argument of a made-up type | shared bank classes, `const CArray<char>&`, as in the PDBs |
| 0x008D23C0 | member of a helper class CGameScriptThingMethods | member of CGameScriptThing, public, virtual and const, as in the PDBs (slot 35 of table 0x012852CC) |

## Wrong Leaf lines

Six rows had a second `// Leaf:` line that names another function: 0x004CF810, 0x00527910, 0x00882BC0 (the name of 0x009AA780), 0x008D58D0 (the name of 0x008D5AA0), 0x008BCFB0 (a pointer form of its constructor that no PDB has), 0x00A9D730 (a name without an address). Only that line goes; their code stays. No other file of the tree has such a second line with a wrong name.

## Shared headers: three switches, all off by default

- **engine/NAnimationEvents_CManager.h**, `..._CONSTRUCTOR`: the inline constructor (FableWin.pdb). Fable.exe has it expanded twice in 0x006FAA90.
- **engine/CMeshDataBankEntry.h**, `..._BANK_FRIEND`: `friend class CMeshDataBank;`. A PDB has no record of a friend. The proof is the call at 0x00A243DA, `call [edx+0Ch]`: slot 3 is Reset, which is private in all three entry classes in both PDBs.
- **engine/CGraphicInfo.h**, `..._ISVALID`: the private inline IsValid (FableWin.pdb) and `friend class CGraphicDataBank;`. The proof is the comparison of Index with -1 at 0x009FD946, inside a member of that class. This block stands apart from GetBank.

- No other row sets these switches, so no other object changes. The header proof on aa7982b162, which has C_NAMES2_4:
  - 1,071 landed rows can reach one of these headers. For 861 the text after the preprocessor is the same as on the head. The other 210, three of them rows of this kit, were compiled; each is equal to Fable.exe, with its test.
  - From C_NAMES2_4, 0x0041C260, 0x0041C090, 0x009FF8D0 and 0x00B2D330 are among those with the same text. 0x00B2EFB0 does not read any of the three headers.

## Tests

- The six rows with changed code have new tests that run the row's own object. All pass with the kit's objects (logs/tests_run.txt).
- With the head's objects all six fail to link, because those objects lack the right names (logs/tests_head.txt).
- One instruction changed at a time (logs/changes.txt):

| Row | Changes | Rejected |
|---|---|---|
| 0x006FAA90 | 51 | 45 |
| 0x00A243B0 | 9 | 9 |
| 0x009FD910 | 12 | 11 |
| 0x008D23C0 | 58 | 58 |
| 0x0089A510 | 50 | 46 |
| 0x0089A880 | 52 | 46 |

- Seventeen changes pass. Sixteen are equivalent or in a loop body that only an empty list could enter wrongly: bits of a flag word that the code masks again, a shift by 31 in place of a comparison, alignment bytes, and three places each in the clean-up loop of a list that is empty there.
- One is a gap: the test of 0x0089A510 has no first thing without an object, so the jump at +0xCD behind NullCoord does not run. That code is equal to Fable.exe by bytes and call targets.
- The six comment rows keep their tests.

## Checks

```
build: 219 rows proven, 3 renames, 5 leafeq, 3 self respells, 3 table lines, 0 predicted moves (tracker check: matches (0 moves)), 0 lines left
3d: orphan_check rc 0 ; orphan check: 0 symbols lose their last address
strong-definition pre-check: 219 row objects, 1393 self hits compiled, 0 clashes, 38 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
OWNLINK C_SLOT_1: 219 owner objects: new rc=0 LNK2005/LNK1169 lines=0; HEAD rc=145 LNK2005/LNK1169 lines=288; gained 0
CALLTARGETS C_SLOT_1: 3454 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 1 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
strict leaf + headers: 219 / 219 MATCH or RELOCATION_MATCH with PASS
KIT_TESTS C_SLOT_1 219 rows, 0 not PASS
PKGATE C_SLOT_1 PASS
KIT_C_SLOT_1_PRECHECK_PASS
```

- In the twelve new objects every used function with an address is equal to it (logs/copies.txt). One copy differs and is not used: `GetTC<CTCWeapon>` (home 0x005C1688) in 0x008D58D0. It was there before, the file changes only a comment.
- Class tables in the six objects: 6 tables, 242 slots; each slot leads to the address that Fable.exe has in it.
- Two tables of other rows in the build read BAD, as on the head: slot 2 of ??_7CAnimFilterBase in 0x00670D50 and 0x00680050. This kit does not change those objects.
- home_change.py --report: 218 rows measured, 218 unchanged, none changes from strong to pick-any or back. 0x01229630, an initializer function without a line in the owner table, is not in the count. The output is in logs/home_report.log.
- Stage hash e409d87f031b329e7cc0079ebbf049012007a535 (66 files), the sha1 of the lines "path, tab, sha1" in FILES.tsv.

## Not checked

- The game was not built or started with these files, and no plain link of all objects was made.

## Landing

- Queue subject: `land: the animation event managers have GetEvents in slot 0 of their table, and two script rows have the real slot names`
- Body: `InitialiseManagers made both managers with a table whose slot 0 destroyed them; Fable.exe has GetEvents there. Two rows get the 78 slot names of CScriptThing from the shared header, three rows the types and the class of the PDBs, six rows lose a wrong Leaf line.`
