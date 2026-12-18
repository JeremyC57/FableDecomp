# CXD_D2_NUISystemTables_1

Base: e418378613351e2c54cee2ad86bd103e35be612e

## Scope

Decisions only for COk and CRedefinerList. The pending check passed seven entries against 27 ledger lines. All five prospective owner addresses are free. No staging or header claims. No verified tracker moves.

## Table identities

Both classes inherit CComponent through CChangingStateComponent. CRedefinerList also has the CScrollableList layer. The shared NUISystem_CComponent.h spells the direct bases CUIInterface, CObserver and CActionParam in that order. The three COk spellings are the P1 reference leads. NUISystem_CRedefinerList.h identifies all three retail tables, which the constructor and scalar deleting destructor install at matching offsets. The two secondary destructor thunks at 00557340 and 00557350 adjust this by 4 and 0x18 before reaching 00557360.

| Subobject | Offset | COk | CRedefinerList |
|---|---|---|---|
| CUIInterface | 0 | 0122faf4 | 0124a994 |
| CObserver | 4 | 0122fad0 | 0124a970 |
| CActionParam | 0x18 | 0122fac8 | 0124a968 |

The three owners 0041cb70, 00556350 and 00557360 each regraded RELOCATION_MATCH with behavior PASS under strict headers and leaf selection using the shared headers. The stock vtgate2.py rejected all nine definitions as unhandled multiple-inheritance table forms. No exception is claimed.

## Alias lookup

At 00556930 the full FindRedefinerForAlias signature in the tracker matches the protected const member declared in NUISystem_CRedefinerList.h. The call in GenerateListItems at 00556a40 resolves to this address. Its implementation compares GetAction and GetSubType while walking a list of key redefiners. This implementation at its own home gave MATCH and behavior PASS. Removing the local copy at 00556a40 changed its leaf length from 1457 to 1517 bytes, though its test passed. The declaration-only edit therefore fails the object proof. Resolve the duplicate definition before landing this name.
