# CX_D8_PKCTRList_1

Base: 60b6fec959b56b9b5304715eb83f9bacd7f09e62

## Scope

The types are CDriver, CEvent, CEventScript, CSegment, CLoadMessage, SDriverIndexNode and SSampleIndexNode. Their lists each have GetFirst, GetLast, GetItemByIndex, Reserve and GetCount in slots 11 through 15. Each specialization has a full set of five decisions. Slot references below identify retail vftables. The module header cited in the basis is the reconstruction's libpk/PKCTRList.h.

This is the first slice of the 149-record unit, limited to 35 records under the 60-record cap. The next slice waits for feedback. LEFT also records a separate unsuccessful libpk port for the coordinator. No PKCTRMorphable edits are part of this kit.

Header claims: none. No header or filename changes. All staged paths replace existing sources or tests. DECISIONS.tsv records the full decorated names checked before editing. PROOF.tsv gives the old and new self for every owner.

## Evidence

These are descriptive entries under PLAN5. No direct PDB or RTTI attribution is claimed. The basis column identifies the supporting source. LABELS.tsv carries the readable labels and DESCRIPTIVE.tsv carries the evidence classification.

| Address | Label | Basis | Reason |
| --- | --- | --- | --- |
| 00c0f220 | `PKCTRList<CDriver>::GetFirst` | `one-source:libpk/PKCTRList.h slot 11 at 012b2288 and 012b2350` | CScriptHost.h types the +0x50 list. Constructor 00c0edf0 installs its table and 00c0eaf0 drains drivers through GetFirst. Both tables point to 00c0f220 in slot 11. |
| 00c0f230 | `PKCTRList<CDriver>::GetLast` | `one-source:libpk/PKCTRList.h slot 12 at 012b2288 and 012b2350` | CScriptHost.h types the +0x50 list. Constructor 00c0edf0 installs its table and 00c0eaf0 drains drivers through GetFirst. Both tables point to 00c0f230 in slot 12. |
| 00c0f240 | `PKCTRList<CDriver>::GetItemByIndex` | `one-source:libpk/PKCTRList.h slot 13 at 012b2288 and 012b2350` | CScriptHost.h types the +0x50 list. Constructor 00c0edf0 installs its table and 00c0eaf0 drains drivers through GetFirst. Both tables point to 00c0f240 in slot 13. |
| 00c0f250 | `PKCTRList<CDriver>::Reserve` | `one-source:libpk/PKCTRList.h slot 14 at 012b2288 and 012b2350` | CScriptHost.h types the +0x50 list. Constructor 00c0edf0 installs its table and 00c0eaf0 drains drivers through GetFirst. Both tables point to 00c0f250 in slot 14. |
| 00c0f260 | `PKCTRList<CDriver>::GetCount` | `one-source:libpk/PKCTRList.h slot 15 at 012b2288 and 012b2350` | CScriptHost.h types the +0x50 list. Constructor 00c0edf0 installs its table and 00c0eaf0 drains drivers through GetFirst. Both tables point to 00c0f260 in slot 15. |
| 00c15220 | `PKCTRList<CEvent>::GetFirst` | `one-source:libpk/PKCTRList.h slot 11 at 012b2848 and 012b4670` | CEventScript.h types the +8 event container. 00c2cbd0 builds it, 00c2d030 destroys it and 00c2cd90 is its typed base destructor. Both tables point to 00c15220 in slot 11. |
| 00c15230 | `PKCTRList<CEvent>::GetLast` | `one-source:libpk/PKCTRList.h slot 12 at 012b2848 and 012b4670` | CEventScript.h types the +8 event container. 00c2cbd0 builds it, 00c2d030 destroys it and 00c2cd90 is its typed base destructor. Both tables point to 00c15230 in slot 12. |
| 00c15240 | `PKCTRList<CEvent>::GetItemByIndex` | `one-source:libpk/PKCTRList.h slot 13 at 012b2848 and 012b4670` | CEventScript.h types the +8 event container. 00c2cbd0 builds it, 00c2d030 destroys it and 00c2cd90 is its typed base destructor. Both tables point to 00c15240 in slot 13. |
| 00c15250 | `PKCTRList<CEvent>::Reserve` | `one-source:libpk/PKCTRList.h slot 14 at 012b2848 and 012b4670` | CEventScript.h types the +8 event container. 00c2cbd0 builds it, 00c2d030 destroys it and 00c2cd90 is its typed base destructor. Both tables point to 00c15250 in slot 14. |
| 00c15260 | `PKCTRList<CEvent>::GetCount` | `one-source:libpk/PKCTRList.h slot 15 at 012b2848 and 012b4670` | CEventScript.h types the +8 event container. 00c2cbd0 builds it, 00c2d030 destroys it and 00c2cd90 is its typed base destructor. Both tables point to 00c15260 in slot 15. |
| 00c15330 | `PKCTRList<CEventScript>::GetFirst` | `one-source:libpk/PKCTRList.h slot 11 at 012b2888 and 012b29b0` | PKCDeferredBank 00c14f90 places this registry at +0x10. 00c2cbd0 inserts the script there through slot 9, as CEventScript.h models. Both tables point to 00c15330 in slot 11. |
| 00c15340 | `PKCTRList<CEventScript>::GetLast` | `one-source:libpk/PKCTRList.h slot 12 at 012b2888 and 012b29b0` | PKCDeferredBank 00c14f90 places this registry at +0x10. 00c2cbd0 inserts the script there through slot 9, as CEventScript.h models. Both tables point to 00c15340 in slot 12. |
| 00c15350 | `PKCTRList<CEventScript>::GetItemByIndex` | `one-source:libpk/PKCTRList.h slot 13 at 012b2888 and 012b29b0` | PKCDeferredBank 00c14f90 places this registry at +0x10. 00c2cbd0 inserts the script there through slot 9, as CEventScript.h models. Both tables point to 00c15350 in slot 13. |
| 00c15360 | `PKCTRList<CEventScript>::Reserve` | `one-source:libpk/PKCTRList.h slot 14 at 012b2888 and 012b29b0` | PKCDeferredBank 00c14f90 places this registry at +0x10. 00c2cbd0 inserts the script there through slot 9, as CEventScript.h models. Both tables point to 00c15360 in slot 14. |
| 00c15370 | `PKCTRList<CEventScript>::GetCount` | `one-source:libpk/PKCTRList.h slot 15 at 012b2888 and 012b29b0` | PKCDeferredBank 00c14f90 places this registry at +0x10. 00c2cbd0 inserts the script there through slot 9, as CEventScript.h models. Both tables point to 00c15370 in slot 15. |
| 00c2dd70 | `PKCTRList<CSegment>::GetFirst` | `one-source:libpk/PKCTRList.h slot 11 at 012b4740 and 012b47d0` | CSegmentFile.h models the concrete list constructed by 00c2dfe0. Deleting destructor 00c2dfc0 calls the CSegment specialization at 00c2dde0. Both tables point to 00c2dd70 in slot 11. |
| 00c2dd80 | `PKCTRList<CSegment>::GetLast` | `one-source:libpk/PKCTRList.h slot 12 at 012b4740 and 012b47d0` | CSegmentFile.h models the concrete list constructed by 00c2dfe0. Deleting destructor 00c2dfc0 calls the CSegment specialization at 00c2dde0. Both tables point to 00c2dd80 in slot 12. |
| 00c2dd90 | `PKCTRList<CSegment>::GetItemByIndex` | `one-source:libpk/PKCTRList.h slot 13 at 012b4740 and 012b47d0` | CSegmentFile.h models the concrete list constructed by 00c2dfe0. Deleting destructor 00c2dfc0 calls the CSegment specialization at 00c2dde0. Both tables point to 00c2dd90 in slot 13. |
| 00c2dda0 | `PKCTRList<CSegment>::Reserve` | `one-source:libpk/PKCTRList.h slot 14 at 012b4740 and 012b47d0` | CSegmentFile.h models the concrete list constructed by 00c2dfe0. Deleting destructor 00c2dfc0 calls the CSegment specialization at 00c2dde0. Both tables point to 00c2dda0 in slot 14. |
| 00c2ddb0 | `PKCTRList<CSegment>::GetCount` | `one-source:libpk/PKCTRList.h slot 15 at 012b4740 and 012b47d0` | CSegmentFile.h models the concrete list constructed by 00c2dfe0. Deleting destructor 00c2dfc0 calls the CSegment specialization at 00c2dde0. Both tables point to 00c2ddb0 in slot 15. |
| 00c30b60 | `PKCTRList<CLoadMessage>::GetFirst` | `one-source:libpk/PKCTRList.h slot 11 at 012b4c30 and 012b4cc0` | 00c308f0 builds the log with validity at +0x30. 00c307e0 inserts the message with string at +4 and serial at +8, and 00c30940 destroys its string. CScriptHost.h types CLoadLog. Both tables point to 00c30b60 in slot 11. |
| 00c30b70 | `PKCTRList<CLoadMessage>::GetLast` | `one-source:libpk/PKCTRList.h slot 12 at 012b4c30 and 012b4cc0` | 00c308f0 builds the log with validity at +0x30. 00c307e0 inserts the message with string at +4 and serial at +8, and 00c30940 destroys its string. CScriptHost.h types CLoadLog. Both tables point to 00c30b70 in slot 12. |
| 00c30b80 | `PKCTRList<CLoadMessage>::GetItemByIndex` | `one-source:libpk/PKCTRList.h slot 13 at 012b4c30 and 012b4cc0` | 00c308f0 builds the log with validity at +0x30. 00c307e0 inserts the message with string at +4 and serial at +8, and 00c30940 destroys its string. CScriptHost.h types CLoadLog. Both tables point to 00c30b80 in slot 13. |
| 00c30b90 | `PKCTRList<CLoadMessage>::Reserve` | `one-source:libpk/PKCTRList.h slot 14 at 012b4c30 and 012b4cc0` | 00c308f0 builds the log with validity at +0x30. 00c307e0 inserts the message with string at +4 and serial at +8, and 00c30940 destroys its string. CScriptHost.h types CLoadLog. Both tables point to 00c30b90 in slot 14. |
| 00c30ba0 | `PKCTRList<CLoadMessage>::GetCount` | `one-source:libpk/PKCTRList.h slot 15 at 012b4c30 and 012b4cc0` | 00c308f0 builds the log with validity at +0x30. 00c307e0 inserts the message with string at +4 and serial at +8, and 00c30940 destroys its string. CScriptHost.h types CLoadLog. Both tables point to 00c30ba0 in slot 15. |
| 00c3ad70 | `PKCTRList<SDriverIndexNode>::GetFirst` | `one-source:libpk/PKCTRList.h slot 11 at 012b54e8 and 012b5578` | CBankProcessor 00c2e0c0 constructs the driver map at +0x0c via 00c3abf0. CBankProcessor.h models its pointer/index pair. SDriverIndexNode follows the adjacent SSampleIndexNode spelling for the driver map. Both tables point to 00c3ad70 in slot 11. |
| 00c3ad80 | `PKCTRList<SDriverIndexNode>::GetLast` | `one-source:libpk/PKCTRList.h slot 12 at 012b54e8 and 012b5578` | CBankProcessor 00c2e0c0 constructs the driver map at +0x0c via 00c3abf0. CBankProcessor.h models its pointer/index pair. SDriverIndexNode follows the adjacent SSampleIndexNode spelling for the driver map. Both tables point to 00c3ad80 in slot 12. |
| 00c3ad90 | `PKCTRList<SDriverIndexNode>::GetItemByIndex` | `one-source:libpk/PKCTRList.h slot 13 at 012b54e8 and 012b5578` | CBankProcessor 00c2e0c0 constructs the driver map at +0x0c via 00c3abf0. CBankProcessor.h models its pointer/index pair. SDriverIndexNode follows the adjacent SSampleIndexNode spelling for the driver map. Both tables point to 00c3ad90 in slot 13. |
| 00c3ada0 | `PKCTRList<SDriverIndexNode>::Reserve` | `one-source:libpk/PKCTRList.h slot 14 at 012b54e8 and 012b5578` | CBankProcessor 00c2e0c0 constructs the driver map at +0x0c via 00c3abf0. CBankProcessor.h models its pointer/index pair. SDriverIndexNode follows the adjacent SSampleIndexNode spelling for the driver map. Both tables point to 00c3ada0 in slot 14. |
| 00c3adb0 | `PKCTRList<SDriverIndexNode>::GetCount` | `one-source:libpk/PKCTRList.h slot 15 at 012b54e8 and 012b5578` | CBankProcessor 00c2e0c0 constructs the driver map at +0x0c via 00c3abf0. CBankProcessor.h models its pointer/index pair. SDriverIndexNode follows the adjacent SSampleIndexNode spelling for the driver map. Both tables point to 00c3adb0 in slot 15. |
| 00c3b300 | `PKCTRList<SSampleIndexNode>::GetFirst` | `one-source:libpk/PKCTRList.h slot 11 at 012b55c0 and 012b5650` | CBankProcessor 00c2e0c0 builds the sample map at +0x3c via 00c3b180. 00c3b0e0 inserts the SSampleIndexNode constructed by 00c3b0c0, as CBankProcessor.h models. Both tables point to 00c3b300 in slot 11. |
| 00c3b310 | `PKCTRList<SSampleIndexNode>::GetLast` | `one-source:libpk/PKCTRList.h slot 12 at 012b55c0 and 012b5650` | CBankProcessor 00c2e0c0 builds the sample map at +0x3c via 00c3b180. 00c3b0e0 inserts the SSampleIndexNode constructed by 00c3b0c0, as CBankProcessor.h models. Both tables point to 00c3b310 in slot 12. |
| 00c3b320 | `PKCTRList<SSampleIndexNode>::GetItemByIndex` | `one-source:libpk/PKCTRList.h slot 13 at 012b55c0 and 012b5650` | CBankProcessor 00c2e0c0 builds the sample map at +0x3c via 00c3b180. 00c3b0e0 inserts the SSampleIndexNode constructed by 00c3b0c0, as CBankProcessor.h models. Both tables point to 00c3b320 in slot 13. |
| 00c3b330 | `PKCTRList<SSampleIndexNode>::Reserve` | `one-source:libpk/PKCTRList.h slot 14 at 012b55c0 and 012b5650` | CBankProcessor 00c2e0c0 builds the sample map at +0x3c via 00c3b180. 00c3b0e0 inserts the SSampleIndexNode constructed by 00c3b0c0, as CBankProcessor.h models. Both tables point to 00c3b330 in slot 14. |
| 00c3b340 | `PKCTRList<SSampleIndexNode>::GetCount` | `one-source:libpk/PKCTRList.h slot 15 at 012b55c0 and 012b5650` | CBankProcessor 00c2e0c0 builds the sample map at +0x3c via 00c3b180. 00c3b0e0 inserts the SSampleIndexNode constructed by 00c3b0c0, as CBankProcessor.h models. Both tables point to 00c3b340 in slot 15. |

## Local checks

- Checked 35 decisions against pending decisions and owner rows. No unresolved decision failures. Applied whole-token maps in scratch. Checked 35 replacement files against base and staged SHA-1 values. Placeholder, assembly, include and header regression checks passed.
- VC7.1 RTM 13.10.3077, catalog flags and retail SHA-1 39fd416ba23a91a89713ec80c789f57ddb22e2c8. Rechecked with includers and strict leaf, all with strict headers. 35 MATCH and 0 RELOCATION_MATCH. All 35 tests passed.
- Whole-object rename comparison passed on 35/35 owners. 0 unchanged-self owners also passed leafeq. Maps are owner-specific. Local labels were regenerated by lmap.
- Compared HEAD and staged objects with pk_all including vtable reachability. Zero gained NEQ copies. No object defines a vftable, so vtgate2 and VT_ACCEPT do not apply.
- Tracker dry run with staged files, self, binding and descriptive changes produced 35 moves via mv.py. 35 standin → agree_descriptive. No new split, loss of agreement, spelling gain or new multi-target binding.
- Header claims are empty, so no include-tree equivalence comparison is needed. All existing source includers are in OWNERS.tsv.
- Additional VC7.1 owner-only DLL link comparison with unresolved externals allowed and one object per translation unit on each side. Both links completed with zero duplicate definitions.

These are local review results. Claude runs the shared landing gate.

## Landing

Queue subject: `land: Name seven PKCTRList specializations from their owners and virtual slots (Codex kit CX_D8_PKCTRList_1)`

Body: Name seven PKCTRList specializations from their owners and virtual slots. The 35 primary decisions account for 35 expected tracker moves. All 35 owners pass retail grading, tests and object comparison. The kit changes no shared header and adds no duplicate definition.
