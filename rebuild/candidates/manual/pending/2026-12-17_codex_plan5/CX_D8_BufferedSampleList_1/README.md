# CX_D8_BufferedSampleList_1

Base: d3a0c2a2826f003c149fc59b2f8d170a1ca5abc2

## Scope and evidence

These eight records cover the buffered sample list. The five forwarders at 00c0f110 through 00c0f150 supersede the corresponding LEFT entries in CXD_D8_PKCTRListSlots_1. No previous build was attempted for these five. That review lacked a source for the element at CScriptHost +0x38. The constructor, destructor and stream lookup now identify it.

The stream load handler 00c267e0 looks up a sample at host +0x38 using a request key. On the creation path 00c0e7e0 constructs the sample at 00c1e110. This calls the CSample base at 00c1eaa0, installs 012b33c0, stores the key at +0x28 and inserts this into host +0x38 through slot 9. Destructor 00c1e180 removes it through slot 8 and calls 00c1eb10. The spelling CBufferedSample follows the DriverGroups and DriverSamples decisions. This kit does not edit those rows or require them to land first.

Constructor 00c0edf0 installs 012b2560 at host +0x38. Comparators 00c0fc90 through 00c0fcf0 use +0x28. Tables 012b2248, 012b2440 and 012b2560 share slots 10 through 15. The retail string at 012b1d14 identifies libpk/PKCTRList.h. The common header supplies the slot map and typed declarations. CBufferedSampleList provides slot 16. These are descriptive names.

| Address | Name | Evidence |
| --- | --- | --- |
| 00c0f110 | `PKCTRList<CBufferedSample>::GetFirst` | List slot 11 calls implementation slot 11 to return the first item. CBufferedSample constructor 00c1e110 inserts this into host +0x38 at slot 9. Host constructor 00c0edf0 sets table 012b2560 there. Comparator 00c0fc90 reads the same key at +0x28. |
| 00c0f120 | `PKCTRList<CBufferedSample>::GetLast` | List slot 12 calls implementation slot 12 to return the last item. CBufferedSample constructor 00c1e110 inserts this into host +0x38 at slot 9. Host constructor 00c0edf0 sets table 012b2560 there. Comparator 00c0fc90 reads the same key at +0x28. |
| 00c0f130 | `PKCTRList<CBufferedSample>::GetItemByIndex` | List slot 13 forwards the index to implementation slot 9. CBufferedSample constructor 00c1e110 inserts this into host +0x38 at slot 9. Host constructor 00c0edf0 sets table 012b2560 there. Comparator 00c0fc90 reads the same key at +0x28. |
| 00c0f140 | `PKCTRList<CBufferedSample>::Reserve` | List slot 14 forwards the requested size to implementation slot 4. CBufferedSample constructor 00c1e110 inserts this into host +0x38 at slot 9. Host constructor 00c0edf0 sets table 012b2560 there. Comparator 00c0fc90 reads the same key at +0x28. |
| 00c0f150 | `PKCTRList<CBufferedSample>::GetCount` | List slot 15 returns the count from implementation slot 10. CBufferedSample constructor 00c1e110 inserts this into host +0x38 at slot 9. Host constructor 00c0edf0 sets table 012b2560 there. Comparator 00c0fc90 reads the same key at +0x28. |
| 00c0f4e0 | `PKCTRList<CBufferedSample>::ForEach` | List slot 10 passes stack visitor 012b2348 to implementation slot 13. CBufferedSample constructor 00c1e110 inserts this into host +0x38 at slot 9. Host constructor 00c0edf0 sets table 012b2560 there. Comparator 00c0fc90 reads the same key at +0x28. |
| 00c0fc00 | `CBufferedSampleList::TransferAllFrom` | List slot 16 at 012b2560 reserves the combined count and moves items through GetFirst, Remove and Add. CBufferedSample constructor 00c1e110 inserts this into host +0x38 at slot 9. Host constructor 00c0edf0 sets table 012b2560 there. Comparator 00c0fc90 reads the same key at +0x28. |

## Header claims and unwind

No shared header is changed. The five forwarder tests use the existing recording fake and do not refer to the template argument. The stack adapter CParam_012b2348 retains its spelling and physical layout in ForEach. Its vtable stays outside this kit. Unwind 01211180 includes parent 00c0f4e0 and retains the common parent symbol.

## Checks

The stock landing gate ended in `KIT_CX_D8_BUFFEREDSAMPLELIST_1_GATES_PASS` on the base above.

- All 7 naming decisions passed the pending ledger and reservation checks. All 8 owners passed behavior tests, with 6 MATCH and 2 RELOCATION_MATCH grades. Every row used strict leaf grading. 8 rows used strict headers and 0 retained the header policy at HEAD.
- The gate verified 6 whole objects under the rename map and 2 leaf comparisons. PROOF.tsv records the per-row results.
- The include, assembly policy and placeholder checks passed. No new header warning appeared. No header changed, so header equivalence was unnecessary.
- The pick-any census recorded 0 equal copies, 7 entries without mapped addresses and zero gained differing copies. The two visitor objects retain their CParam_012b2348 vtable. The before and after vtable reports were identical.
- The residual binder and orphan checks passed. The gate found no strong-definition clash or new duplicate at link time. The gate found no new multi-target relocation symbol. The relocation table is unchanged.
- The tracker reproduced all 8 expected changes, 7 from standin to agree_descriptive, 1 from standin to agree_std. No record entered a split status.

LEFT.tsv is empty.

## Scratch checkout correction

The first stock run verified all eight tracker moves and stopped at booking because the sparse scratch checkout omitted `rebuild/candidates/manual/pending/2026-12-10_codex_pass32/RESERVED.tsv`. The missing file was restored only in scratch from the exact base above. All bookkeeping inputs matched the base Git objects. The staged kit was compared byte for byte with the original handback, the scratch source and oracle files were restored, and the complete stock gate ran again on the same kit without any changes to code, proof, or gate tools. The successful gate log is in `logs/gate.log`. The initial stop and audit files are retained separately in the producer's scratch records. Booking dropped zero unmatched rows and changed zero reservation entries.

## Landing

Queue subject: `land: Name the libpk buffered sample list (Codex kit CX_D8_BufferedSampleList_1)`

Body: Identify CBufferedSample in five list forwarders and the visitor. Name the transfer operation and keep the existing unwind symbol synchronized with the visitor. All 8 rows pass the landing gate. The kit leaves shared headers unchanged.
