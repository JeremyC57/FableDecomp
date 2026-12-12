# C32X run s3a: 0x00A43CD0 std::vector<CLipSyncDataBankEntry>::_M_fill_insert (land AFTER s3ai)

Codex pass 32 row, source unchanged. The test is Codex's with one C32X line: `#define FABLE_TEST_LINK_SUBJECT`, so it links the row object (its include of the row is declaration-only in that mode).

| Row | Leaf | Test |
|---|---|---|
| 0x00A43CD0 | `?_M_fill_insert@?$vector@VCLipSyncDataBankEntry@@V?$allocator@VCLipSyncDataBankEntry@@@std@@@std@@QAEXPAVCLipSyncDataBankEntry@@IABV3@@Z` | links the row: zero insert, both sides of the spare-capacity branch, reallocation, an aliased source, null handles, reference counts. PASS. |

- Grades: strict and plain RELOCATION_MATCH.
- Name: STLport's own member, instantiated for CLipSyncDataBankEntry. Retail caller: landed resize 0x00A43F20 (vector<CLipSyncDataBankEntry>) binds this exact spelling (reloc_bindings, witness 00a43f20). The tracker already has 0x00A43CD0 as agree_std under this spelling; no DESCRIPTIVE_NAMES line (std name).
- MANIFEST_RELABEL: the manifest's `Vector_InsertRange_CDataBankTextEntry` becomes `_M_fill_insert` on the vector class (this is the STANDIN_LEAF warning).
- BOUNDS: none (the start is known).

## Landing order
After s3ai. s3ai respells the helpers this row calls (0x00A43500, 0x00A43630, 0x00A43670, 0x00A43720, 0x00A43B20) from NGameText::CDataBankTextEntry / stand-in names to their CLipSyncDataBankEntry instantiations.
- Alone (evidence/PK_00a43cd0.tsv against HEAD's tables), fx/gained.py reports 6 holds: the helper copies read NOADDR because HEAD's table spells them for the other type (evidence/GAINED.txt).
- With s3ai landed (postpk s3ai,s3a; evidence/PK_group_00a43cd0.tsv): EQ 8, NOADDR 25; fx/gained.py 0 holds (evidence/GAINED_group.txt); postpk OK (evidence/POSTPK_group.txt).
- TABLE_CHANGES: 4 adds, witness 00a43cd0. The fifth pair (`__uninitialized_copy<CLipSyncDataBankEntry>` at 00a43630) is dropped: s3ai's replace already creates it. tabsim (s3ai then s3a): 0 misses.

## Gates (evidence/GATES.txt)
- 00a43cd0: strict RELOCATION_MATCH PASS, nonstrict RELOCATION_MATCH PASS, purity genuine/genuine, banned -, pk [2 EQ, 31 NOADDR, leaf] against HEAD, link [definers=2, own_dups=0], test links-row.
- The gate line's "4 moves, 3 new splits" is this row alone, without s3ai.

## Tracker (evidence/TRACKER_SIM.tsv = fx/groupsim s3ai + s3a)
- 5 moves, all owned by s3ai (EXPECTED_MOVES there); this run's own EXPECTED_MOVES is empty. 0 new splits.
- deflink over s3ai's ten objects and this object: 0 duplicates (runs/s3ai/evidence/DEFLINK_s3ai_s3a.txt).

## T3_PORT_QUEUE lines settled
None (case-insensitive grep: no line).
