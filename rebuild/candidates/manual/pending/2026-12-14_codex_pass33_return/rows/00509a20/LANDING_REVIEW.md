# 00509a20

The final classification is OWNER_DEPENDENT. Frozen stock reports one incompatible copy. The staged 45-object check resolves it with the 00501d30 +0x3b8 list-base binding. The latest test defines zero landed functions when invoked with its guard and passes both native link orders. [Final receipts](compatibility/VERIFIED_OWNER_LINKS.json)

## Initial survey

- grade: REBOUND 3120B/92rel/0diff
- purity: PASS source scan
- copies: branch 234 NOADDR, 55 EQ, 14 EQ_AMBIG, 1 NEQ, 0 reached NOADDR
- strong: PASS
- names: leaf spelling; PDB basis in row packet
- tracker: 17 split relocations across byte-equal bodies
- vftable: none emitted
- test: LINKED_RUN_PASS, 57 owned fixture names in full source index, 27 registry names

## Verified mesh stats loader and its two callers

The verified const C3DMeshInfo::BeginLoadingStats owner at 00a24a80 matches all 580 bytes and 18 operands. Both calls in 00a25530 now select it. The sibling BeginLoading at 00a256f0 matches 637 bytes and 19 operands. The original CResourceBank::AddToLoadingQueue at 009fc3d0 matches 52 bytes. The three independently compiled /Od tests each passed 8,192 cases in both link orders. PE decoding confirms all 37 operand destinations of the two loaders in both orders. The retail RTTI identifies the nested C3DMeshInfo::CMeshData vtable. FableWin identifies the long MeshLoadingPriority and private static CMeshDataBank::NextMeshID from their actual accesses. With the real stats loader linked, the guarded navigation test runs 8,192 cases in each order with 115/116 complete native bodies, 448 physical fields per order and 200 distinct one-to-one retail/PE destinations. Both asynchronous bank I/O calls are explicit test services in the standalone loader exercise. Frozen 00509a20 remains OWNER_DEPENDENT on the derived-list versus list-base destructor operand at 00501d30 +0x3b8. The one-binding recheck clears all 49 staged objects. [Linked loader fields](compatibility/nav-loading-stats-owner/MATCHED_UNIT_FIELDS.tsv) · [Original symbols](compatibility/nav-loading-stats-owner/PDB_SELF_NAMES.tsv) · [Debug donor calls](compatibility/nav-loading-stats-owner/FABLEWIN_CALLS.tsv)

## Rechecked parser binding and retained owners

The missing-test hold has passing production-linked runs. The frozen checker still rejects the derived destructor copy in 00509a20, 00404720, 004047d0 and 00501d30. The conditional result requires 48 local owner updates and one change to the caller registry. [The proposal](compatibility/navigation-parser-caller/registry-proposal/PROPOSED_BINDING_REPLACEMENT.tsv) changes only the symbol at 00501d30 +0x3b8. The field at 005020e8, target 004046b0 and caller 00501d30 all stay fixed. Replace the std::list<CStringParserCommentBoundaries> destructor spelling there with std::_List_base<CStringParserCommentBoundaries, std::allocator<CStringParserCommentBoundaries> >::~_List_base. The complete decorated strings and hashes appear in [REGISTRY.json](compatibility/navigation-parser-caller/stock-repeat/REGISTRY.json).

The proposed base destructor at 004046b0 is 62 bytes and frees its nodes and sentinel through 00bfea14 at +0x16 and +0x34. The derived destructor at 00404710 is a five-byte jump to that base. [Independent byte and operand checks](compatibility/navigation-parser-caller/stock-repeat/DESTRUCTORS.tsv) cover all four derived copies even though the corrected registry no longer assigns them an address. [The exact raw string search](compatibility/navigation-parser-caller/stock-repeat/PDB_NAMES.tsv) found the derived spelling in Ego_d and FableWin. It found no raw terminated base spelling. The base name follows the existing NF245 owner and the independent 00998570 binding. Both parser images select 004046b0.obj at the corrected call. The navigation images select the same body from 00509a20.obj and 004046b0.obj respectively.

The unmodified stock checker ran on [49 objects twice each](compatibility/navigation-parser-caller/stock-repeat/STOCK.tsv), including the shared 004016b0 and 009fc440 owners. All primary lengths and nonrelocation bytes agree. Frozen results retain those four failures. Applying the one substitution on a local registry copy yields zero incompatible copies and zero reached unbound copies. The guarded navigation, expanded navigation and parser links each passed 8,192 cases in both orders [on replay](compatibility/navigation-parser-caller/stock-repeat/REPLAY.tsv). Expanded navigation includes 115 and 116 complete bodies with 448 fields in each order. Two deeper search services remain supplied by tests. The original registry is unchanged.
