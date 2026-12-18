# CXD_C8_BankRecordLists_1

Base: 184e8cd590ffecc720fd4e347b77c04ea5ee67d0

This class-first decision set covers the three lists inside CBankData. The 12 parent decisions and three vftables passed the pending checker. The 18 unwind records inherit their parent symbols. All 33 tracker records were open. The 15 spellings are descriptive. No PDB or RTTI name was found. Each parent and table will need a descriptive line with the basis in DECISIONS.tsv and the note “no PDB / RTTI name found; insufficient naming evidence”.

## Placement

| Record type | Offset | Owner ctor | Owner dtor | List ctor | List dtor | List table | Slot 4 |
| --- | --- | --- | --- | --- | --- | --- | --- |
| SSampleHeader | +0x00 | 00c304f0 | 00c30550 | 00c30400 | 00c302b0 | 012b4b48 | 00c303a0 |
| SDriverRecord | +0x10 | 00c305e0 | 00c30640 | 00c30450 | 00c30300 | 012b4b90 | 00c303c0 |
| CEventRecord | +0x20 | 00c306d0 | 00c30730 | 00c304a0 | 00c30350 | 012b4bd8 | 00c303e0 |

The CBankData constructor 00c2eed0 and destructor 00c2ef30 already bind each outer CRecordList specialization by name. Use their existing nonvirtual owner signatures. The outer functions build a mode-1 list, select tree storage through slot 6 and drain records before the final cleanup. Model this owner as a wrapper around the concrete list at offset zero.

The concrete CBankRecordList is the 16-byte object in libpk/CBankProcessor.h. Its member at +4 points to its embedded PKCTRMorphable at +8. The one-argument list constructor forwards the argument directly to 00c185b0, whose long mode is declared in PKCTRMorphable.h. The destructor follows the virtual slot 4 declaration in PKCTRList.h. Each slot 4 thunk calls the corresponding destructor before conditional deallocation.

I checked all 18 entries of each table in the retail executable. The tables at 012b4a70, 012b4ab8 and 012b4b00 share the corresponding comparator, list and transfer methods. Their deleting destructors differ, so they retain separate identities. The proposed names apply only to the tables in the placement table above.

## Integration

These are decisions only. The shared CBankProcessor.h model requires a port by the owning lane, including the long constructor overload, destruction and handling of the existing default constructor declaration. Coordinate with PKCTRList, PKCTRMorphable and the bank transfer work before proving the list implementations. Reconcile the three slot 4 binders currently labelled CLandscapeBackgroundPatch, the three table spellings per list and the tests in the same port. Keep the existing CBankData bindings.

| Parent | Unwind rows |
| --- | --- |
| 00c302b0 | 01213dd0 |
| 00c30300 | 01213df0 |
| 00c30350 | 01213e10 |
| 00c30400 | 01213e30 |
| 00c30450 | 01213e50 |
| 00c304a0 | 01213e70 |
| 00c304f0 | 01213e90, 01213e98 |
| 00c30550 | 01213eb0, 01213eb8 |
| 00c305e0 | 01213ed0, 01213ed8 |
| 00c30640 | 01213ef0, 01213ef8 |
| 00c306d0 | 01213f10, 01213f18 |
| 00c30730 | 01213f30, 01213f38 |

No selected address was left unresolved. There is no build or gate claim.
