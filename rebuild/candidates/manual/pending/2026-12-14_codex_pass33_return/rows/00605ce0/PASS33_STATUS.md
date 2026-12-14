# 00605ce0 CTCInventoryMap::UpdateVisitedRegions

The packet records test_port as the first hold. Rewrite the test so it links the row's own object and nothing else from the tree: a fixture for every callee under its retail mangled name, no second definition of the row, no definition of a symbol a landed row defines (no LNK2005), and #define FABLE_TEST_LINK_SUBJECT if the test includes the row source.

| Check | Evidence |
| --- | --- |
| source bytes | 1226 |
| native extent | 1226 |
| nonrelocation differences | 0 |
| coff fields | 65 |
| stock counted fields | 61 |
| strict leaf | True |
| stock leaf extent known | True |
| leaf operand verification | PRIOR_RECEIPT=1,STRING=4,TREE=60 |
| native aligned operand verification | aligned to matched body |
| test mode | optimized subject + fixture |
| run | 25920 inventory map, event-boundary and UI ownership cases  /  00605ce0_TEST PASS |
| fixture existing names | 12 |
| fixture registry only | 5 |
| purity | PASS source scan |
| pk incompatible | 0 |
| pk reached unbound | 0 |
| extra strong | 0 |
| leaf donor | Ego_d.pdb,Ego_r.pdb,FableWin.pdb |
| primary split fields | 3 |
| all matching body split fields | 3 |
| family adjusted split fields | 0 |
| all assigned adjusted split fields | 0 |
| vtables | none emitted |
| stock errors | 0 |
| stock warnings | 0 |
| related units | 2 |
| preexisting matched copy split fields | 0 |
| full verification | HELD |

The associated source, object and run logs are in this directory. FUNCTION_CHECK.tsv and ALL_OPERAND_CHECK.tsv cover separately emitted functions. VTABLE_CHECK.tsv lists the individual virtual slots. PDB_SPELLINGS.tsv records the original spelling searches. The stock checker receipts are in ../../checks/00605ce0/.

The proposed respellings are in respell/PASS33_FAMILY.tsv. The adjusted split count assumes all those changes together and does not certify the fixtures or the names.

## Complete production-owner coverage

Both guarded links select original production implementations for all 12 catalogued primary fixture names. The 9,571-byte CreateMiniMapMarkers and 1,890-byte ConstructRegionDescription are the unchanged landed objects and match every linked byte after resolving all 364 and 81 fields. The complete checks cover 24 bodies and 555 operands in the owners-first PE and 25 bodies and 556 operands in the reverse PE. Every literal and float was compared at its selected address. The 12-service configurations pass 10,368 event-only cases apiece. The standalone and ten-owner groups cover all 25,920 cases, including the UI refresh paths. The 19 selected supplemental catalogued services in each 12-service PE are below the original fixture boundary. [Complete PE field checks](compatibility/panel-cold-boundary/NATIVE_SELECTED_FIELDS.tsv) · [Twelve owner selections](compatibility/panel-cold-boundary/PRIMARY_FIXTURE_SELECTION.tsv) · [Supplemental services](compatibility/panel-cold-boundary/SUPPLEMENTAL_SELECTION.tsv)

Owner-first contains 24 audited bodies and 555 fields. Owner-last contains those same 24 bodies and fields plus CCountedPointer<NUISystem::CComponent>::ReleaseData at 004291de, emitted by 00605ce0.obj. Its full 44-byte body matches retail. Its sole REL32 operand at +0x1e selects LIBC:delete.obj at 0040837b, corresponding to retail operator delete at 00bfe9bc. The owner-first map contains no separate ReleaseData symbol. All 49 selections and 1,111 operands across both images were checked successfully.

The primary source and its 25,920-case test compile and run as two objects. Landing remains owner-dependent. The frozen names split three physical fields and the 0050e540 and 006178f0 owner updates reconcile those fields. The guarded panel builds use nine local respells and eight related owner updates listed in VERIFIED_OWNER_LINKS.json.
