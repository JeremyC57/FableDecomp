# 007d75a0

- grade: REBOUND 465B/9rel/0diff
- purity: PASS source scan
- copies: branch 13 EQ, 40 NOADDR, 0 reached NOADDR
- strong: PASS
- names: leaf spelling; PDB basis in row packet
- tracker: 0 split relocations across byte-equal bodies
- vftable: 4 tables, 85 slots, 2 findings
- test: LINKED_RUN_PASS, 149 owned fixture names in full source index, 80 registry names

??_7CCardDef@@6B@ 0: ??_ECCardDef@@UAEPAXI@Z 004ec0d4 PRIOR_RECEIPT, self ?CCardDef_ScalarDeletingDestructor@@YIPAXPAXHI@Z
??_7CCardDef@@6B@ 19: ?Copy@CCardDef@@UAEXPBVCDefClassBase@@@Z 004ec0f0 PRIOR_RECEIPT, self ?CCardDef_Copy@@YIXPAVCCardDef@@HPBVCDefClassBase@@@Z

## Card owner verification

The original hold was two incompatible pick-any copies. The primary GetRandomCard body now matches 465 bytes with all nine relocation fields resolved. The stock check reports 13 exact copies and 40 unassigned entries. None of those 40 is reached by the leaf. The earlier 102-byte base assignment is archived in [the prior trial](compatibility/card-value-assignment/prior-102-byte-base). All three PDBs identify the [card assignment](compatibility/card-value-assignment/verified/ASSIGNMENT_NAMES.tsv). It copies the base, manager, global index, flags, name, map and card values in declaration order. The inlined assignment leaves the separate 77-byte CDefClassBase assignment with its own owner.

Conditional on 37 local owner updates. 7,168 draws and 315 assignment, copy and deletion cases per order. 98 exact bodies and 144 fields each. Production owns all 51 retained of 149 original names. One auxiliary load service.

[The local receipt](compatibility/VERIFIED_OWNER_LINKS.json) lists every dependency. The standalone typed test passes in both orders. In its reverse link the /Od fixture supplied four non-native deleting destructors, documented in [the original replays](compatibility/replay63/DELETING.tsv). The [separate owner link](compatibility/card-value-assignment/verified/single-counter/INPUTS.tsv) uses the unchanged primary object with preloaded game data. It calls the real card method and checks the random seed, output, live string count, pack reads and references. Its independent map tests allocate or reuse storage and copy and delete real cards. Both orders retain all 85 subject slots and 12 resource slots. [Physical entries](compatibility/card-value-assignment/verified/single-counter/SLOTS.tsv) identify the tables and providers. The six deleting destructors match their native bodies. [The field report](compatibility/card-value-assignment/verified/single-counter/NATIVE_FIELDS.tsv) shows one linked destination per retail target within each order. The linkers reported LNK4078 on read-only data section attributes.

The [name changes](compatibility/card-value-assignment/verified/single-counter/STAGED_NAMES.tsv) include the two CCardDef slot replacements and the map and algorithm template specializations. [PDB checks](compatibility/card-value-assignment/verified/single-counter/PDB_NAMES.tsv) record raw terminated hits and misses. A miss is not proof of absence. The caller and typed template arguments provide the basis for the STLport instances. [Allocator proposals](compatibility/card-value-assignment/verified/single-counter/proposal/ALLOCATOR_PROPOSALS.tsv) distinguish assignment at 00431f90, which passes const iterators to 0043212b, from reserve at 009b4d80, which passes mutable iterators to 009b2780. STLport 4.6.2 _vector.h lines 491–515 and _vector.c lines 50 and 95 support that protected member template. The old isolated 0043212b pick-any report compares its const specialization to the stale 009b2780 binding. The full stock check of 82 production objects reports 69 EQ, 116 EQ_AMBIG, 293 unreached NOADDR and no NEQ in both the frozen and proposed registries. The [independent allocator test](compatibility/card-value-assignment/verified/vector/direct/INPUTS.tsv) exercises assignment, self-assignment, reserve and both iterator types in 8,192 cases per order. The [guarded header additions](compatibility/card-value-assignment/verified/single-counter/header-replay/PATCHES.json) reproduce 24, 10 and 54 function bodies and their relocations for 0046ee98, 0046644c and the primary.

CDefinitionManager::LoadDef remains an explicit fixture for counting lookups. The string and current-manager globals are test data. The 39-byte CCardDef copy constructor is exercised by the supplementary driver only and has no independently assigned native entry. The ordinary five-byte CCardDef destructor transfer to 00430300 is distinct from the 33-byte native cleanup at 007d7950. It is unassigned and unreached in the primary. Neither is counted as an exact match. The receipts are conditional on local owners and preserve the original registry and diagnostic links.
