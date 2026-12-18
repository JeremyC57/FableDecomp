# CXD_C8_CodaObjectList_1

Base: 3b356798ad9b1737b955d991ab0833c20c99e1a0

## Scope

Ten CODEX decisions cover groups CNodePool and CCodaObjectList plus 00c3c980 in module C8 00C3. All ten tracker entries were split_unknown. The pending checker accepted the ten decisions against 30 ledger lines with the binder rows included. The reservation checker returned RESERVED_OK for the decisions. No source or table changes are staged. No header is claimed. LEFT.tsv has no omitted decisions.

## Why this is a decisions-only return

The constructor supplies the class vftable. The callers use the class name on a global list as well as embedded members. The class change requires the vftable at 012b586c, the two list helpers at 00c4ced0 and 00c4cef0, and the deleting destructor at 00c3cb00. All four are parked. Lane C has the static at 0143bc00, the initializer 01224b80 and the cleanup thunk 0122ae10. Keep those addresses under their existing ownership. The existing shared class model in rebuild/include/engine/CCodaContext.h gives the 20-byte layout, CreateStatic, GetFree, Add and RemoveFree.

## Evidence

I compared the GameCODA 2.10 release CODAApi.lib (SHA-256 a1068a241b4447465b21ff7dcefd1b949888baacde4a9b2af091479537abcca9) with the retail Fable.exe (SHA-1 39fd416ba23a91a89713ec80c789f57ddb22e2c8). DECISIONS.tsv gives the SDK symbols, COFF sections, byte counts and evidence per name. The first nine entries are consecutive Release/ObjectList.obj sections in retail order with zero differences outside the SDK relocation fields. I checked every relocation target separately.

| Retail | Method | Target or distinguishing evidence |
|---|---|---|
| 00c3c8a0 | Constructor | Restores 012b586c, initializes the free count to -1 |
| 00c3c8c0 | CreateStatic | CCodaObject::Insert at 00c4ced0 |
| 00c3c930 | Release | The destructor calls it at 00c3cadb |
| 00c3c980 | IsCreated | The signed free count and active count reproduce the destructor predicate |
| 00c3c9a0 | GetFree | This four-byte getter has independent support in the typed call from 00c3db80 |
| 00c3c9b0 | Add | CCodaObject::Insert at 00c4ced0 |
| 00c3c9e0 | Remove | CCodaObject::Remove at 00c4cef0 |
| 00c3ca00 | AddFree | CCodaObject::Insert at 00c4ced0 |
| 00c3ca30 | RemoveFree | CCodaObject::Remove at 00c4cef0 |
| 00c3caa0 | Virtual destructor | Retail adds an exception frame. The same vftable stores bracket the same conditional Release call. |

The two callees match Release/Object.obj sections 10 and 12 in full, 31 and 37 bytes respectively. The neighboring RemoveFreeObject at 00c3ca50 also agrees with section 33, including its 00c4cef0 target. That row already has an agreed descriptive name and is outside this return.

The destructor evidence is a structural match. Retail stores the list table at 00c3cabd, reads the count at +10h, checks the sign at +0ch, calls 00c3c930 when needed and restores the CCodaObjectBase table 012b5868 at 00c3cae4. SDK section 37 has the same operations and three corresponding relocations. At application time use the vendor basis for these names, including a DESCRIPTIVE entry per SDK-only spelling.
