# 00509a20 CWorldMap::GetMapNavigationAreaUpdateInfo

The packet records no_test as the first hold. Write a self-contained behaviour test (C++03, /Od /W3, no /EHsc, include/ only) that links the row object, with a case for every condition in the row and fixtures for its callees.

| Check | Evidence |
| --- | --- |
| source bytes | 3120 |
| native extent | 3120 |
| nonrelocation differences | 0 |
| coff fields | 92 |
| stock counted fields | 86 |
| strict leaf | True |
| stock leaf extent known | True |
| leaf operand verification | PRIOR_RECEIPT=8,STRING=6,TREE=78 |
| native aligned operand verification | aligned to matched body |
| test mode | optimized subject + fixture |
| run | 8192 independent deep-copy and native filtered-scan, map topology, switchable collision, action and transition scenarios  /  00509a20_TEST PASS |
| fixture existing names | 57 |
| fixture registry only | 27 |
| purity | PASS source scan |
| pk incompatible | 1 |
| pk reached unbound | 0 |
| extra strong | 0 |
| leaf donor | Ego_d.pdb,Ego_r.pdb,FableWin.pdb |
| primary split fields | 5 |
| all matching body split fields | 17 |
| family adjusted split fields | 0 |
| all assigned adjusted split fields | 0 |
| vtables | none emitted |
| stock errors | 0 |
| stock warnings | 1 |
| related units | 43 |
| preexisting matched copy split fields | 0 |
| full verification | OWNER_DEPENDENT |

The associated source, object and run logs are in this directory. FUNCTION_CHECK.tsv and ALL_OPERAND_CHECK.tsv cover separately emitted functions. VTABLE_CHECK.tsv lists the individual virtual slots. PDB_SPELLINGS.tsv records the original spelling searches. The stock checker receipts are in ../../checks/00509a20/.

The proposed respellings are in respell/PASS33_FAMILY.tsv. The adjusted split count assumes all those changes together and does not certify the fixtures or the names.

The packet’s original detail follows.

batch y1: listed under unit OWN:004fab10 but stays held by many other units | batch y1: listed under unit OWN:004fab10 but stays held by many other units

## Current parser and navigation evidence

OWNER_DEPENDENT. The guarded test defines zero catalogued functions and all direct calls resolve to production. Two 8192-case link orders, 108/109 complete bodies, 427 fields and 185 unique destinations per PE. Two deeper area-search test services. One verified derived/list-base registry correction clears all 45 staged objects. Frozen incompatible in 00509a20, 00404720, 004047d0, 00501d30. Staged incompatible 0, reached-unbound 0. Both original calls from 00a25530 select the const 00a24a80 BeginLoadingStats owner at +0xde and +0x170. [Owner and registry requirements](compatibility/VERIFIED_OWNER_LINKS.json)

## Verified mesh stats loader and its two callers

The verified const C3DMeshInfo::BeginLoadingStats owner at 00a24a80 matches all 580 bytes and 18 operands. Both calls in 00a25530 now select it. The sibling BeginLoading at 00a256f0 matches 637 bytes and 19 operands. The original CResourceBank::AddToLoadingQueue at 009fc3d0 matches 52 bytes. The three independently compiled /Od tests each passed 8,192 cases in both link orders. PE decoding confirms all 37 operand destinations of the two loaders in both orders. The retail RTTI identifies the nested C3DMeshInfo::CMeshData vtable. FableWin identifies the long MeshLoadingPriority and private static CMeshDataBank::NextMeshID from their actual accesses. With the real stats loader linked, the guarded navigation test runs 8,192 cases in each order with 115/116 complete native bodies, 448 physical fields per order and 200 distinct one-to-one retail/PE destinations. Both asynchronous bank I/O calls are explicit test services in the standalone loader exercise. Frozen 00509a20 remains OWNER_DEPENDENT on the derived-list versus list-base destructor operand at 00501d30 +0x3b8. The one-binding recheck clears all 49 staged objects. [Linked loader fields](compatibility/nav-loading-stats-owner/MATCHED_UNIT_FIELDS.tsv) · [Original symbols](compatibility/nav-loading-stats-owner/PDB_SELF_NAMES.tsv) · [Debug donor calls](compatibility/nav-loading-stats-owner/FABLEWIN_CALLS.tsv)

## Rechecked parser binding and retained owners

The missing-test hold has passing production-linked runs. The frozen checker still rejects the derived destructor copy in 00509a20, 00404720, 004047d0 and 00501d30. The conditional result requires 48 local owner updates and one change to the caller registry. [The proposal](compatibility/navigation-parser-caller/registry-proposal/PROPOSED_BINDING_REPLACEMENT.tsv) changes only the symbol at 00501d30 +0x3b8. The field at 005020e8, target 004046b0 and caller 00501d30 all stay fixed. Replace the std::list<CStringParserCommentBoundaries> destructor spelling there with std::_List_base<CStringParserCommentBoundaries, std::allocator<CStringParserCommentBoundaries> >::~_List_base. The complete decorated strings and hashes appear in [REGISTRY.json](compatibility/navigation-parser-caller/stock-repeat/REGISTRY.json).

The proposed base destructor at 004046b0 is 62 bytes and frees its nodes and sentinel through 00bfea14 at +0x16 and +0x34. The derived destructor at 00404710 is a five-byte jump to that base. [Independent byte and operand checks](compatibility/navigation-parser-caller/stock-repeat/DESTRUCTORS.tsv) cover all four derived copies even though the corrected registry no longer assigns them an address. [The exact raw string search](compatibility/navigation-parser-caller/stock-repeat/PDB_NAMES.tsv) found the derived spelling in Ego_d and FableWin. It found no raw terminated base spelling. The base name follows the existing NF245 owner and the independent 00998570 binding. Both parser images select 004046b0.obj at the corrected call. The navigation images select the same body from 00509a20.obj and 004046b0.obj respectively.

The unmodified stock checker ran on [49 objects twice each](compatibility/navigation-parser-caller/stock-repeat/STOCK.tsv), including the shared 004016b0 and 009fc440 owners. All primary lengths and nonrelocation bytes agree. Frozen results retain those four failures. Applying the one substitution on a local registry copy yields zero incompatible copies and zero reached unbound copies. The guarded navigation, expanded navigation and parser links each passed 8,192 cases in both orders [on replay](compatibility/navigation-parser-caller/stock-repeat/REPLAY.tsv). Expanded navigation includes 115 and 116 complete bodies with 448 fields in each order. Two deeper search services remain supplied by tests. The original registry is unchanged.
