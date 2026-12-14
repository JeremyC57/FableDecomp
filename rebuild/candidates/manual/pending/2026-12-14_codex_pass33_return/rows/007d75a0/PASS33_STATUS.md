# 007d75a0 CTCTavernGameCardPairs::GetRandomCard

The packet records pk_all as the first hold. Make the inline body equal retail's copy (header inline text, flags) or stop emitting a copy that retail took from another object.

| Check | Evidence |
| --- | --- |
| source bytes | 465 |
| native extent | 465 |
| nonrelocation differences | 0 |
| coff fields | 9 |
| stock counted fields | 9 |
| strict leaf | True |
| stock leaf extent known | True |
| leaf operand verification | TREE=9 |
| native aligned operand verification | aligned to matched body |
| test mode | optimized subject + fixture |
| run | 7168 deterministic card draws verified  /  007d75a0_TEST PASS |
| fixture existing names | 149 |
| fixture registry only | 80 |
| purity | PASS source scan |
| pk incompatible | 0 |
| pk reached unbound | 0 |
| extra strong | 0 |
| leaf donor | Ego_d.pdb,Ego_r.pdb,FableWin.pdb |
| primary split fields | 0 |
| all matching body split fields | 0 |
| family adjusted split fields | 0 |
| all assigned adjusted split fields | 0 |
| vtables | 4 tables and 85 slots. Frozen slots 0 and 19 on CCardDef have two historical names replaced by 004ec0d4 and 004ec0f0. |
| stock errors | 0 |
| stock warnings | 0 |
| related units | 3 |
| preexisting matched copy split fields | 0 |
| full verification | VERIFIED WITH 37 LOCAL OWNER UPDATES |

The associated source, object and run logs are in this directory. FUNCTION_CHECK.tsv and ALL_OPERAND_CHECK.tsv cover separately emitted functions. VTABLE_CHECK.tsv lists the individual virtual slots. PDB_SPELLINGS.tsv records the original spelling searches. The stock checker receipts are in ../../checks/007d75a0/.

The proposed respellings are in respell/PASS33_FAMILY.tsv. The adjusted split count assumes all those changes together and does not certify the fixtures or the names.

The packet’s original detail follows.

not started by C32W (context budget; work order steps 2-5 after R-PK-GSELF). C32V gate stands: pk_all: 2 NEQ copy(ies) (pk/007d75a0.tsv) | bounds: CODE tail: next real code at 007d7780 (GAP) before the next manifest start; needs a BOUNDS li

## Card owner verification

The original hold was two incompatible pick-any copies. The primary GetRandomCard body now matches 465 bytes with all nine relocation fields resolved. The stock check reports 13 exact copies and 40 unassigned entries. None of those 40 is reached by the leaf. The earlier 102-byte base assignment is archived in [the prior trial](compatibility/card-value-assignment/prior-102-byte-base). All three PDBs identify the [card assignment](compatibility/card-value-assignment/verified/ASSIGNMENT_NAMES.tsv). It copies the base, manager, global index, flags, name, map and card values in declaration order. The inlined assignment leaves the separate 77-byte CDefClassBase assignment with its own owner.

Conditional on 37 local owner updates. 7,168 draws and 315 assignment, copy and deletion cases per order. 98 exact bodies and 144 fields each. Production owns all 51 retained of 149 original names. One auxiliary load service.

[The local receipt](compatibility/VERIFIED_OWNER_LINKS.json) lists every dependency. The standalone typed test passes in both orders. In its reverse link the /Od fixture supplied four non-native deleting destructors, documented in [the original replays](compatibility/replay63/DELETING.tsv). The [separate owner link](compatibility/card-value-assignment/verified/single-counter/INPUTS.tsv) uses the unchanged primary object with preloaded game data. It calls the real card method and checks the random seed, output, live string count, pack reads and references. Its independent map tests allocate or reuse storage and copy and delete real cards. Both orders retain all 85 subject slots and 12 resource slots. [Physical entries](compatibility/card-value-assignment/verified/single-counter/SLOTS.tsv) identify the tables and providers. The six deleting destructors match their native bodies. [The field report](compatibility/card-value-assignment/verified/single-counter/NATIVE_FIELDS.tsv) shows one linked destination per retail target within each order. The linkers reported LNK4078 on read-only data section attributes.

The [name changes](compatibility/card-value-assignment/verified/single-counter/STAGED_NAMES.tsv) include the two CCardDef slot replacements and the map and algorithm template specializations. [PDB checks](compatibility/card-value-assignment/verified/single-counter/PDB_NAMES.tsv) record raw terminated hits and misses. A miss is not proof of absence. The caller and typed template arguments provide the basis for the STLport instances. [Allocator proposals](compatibility/card-value-assignment/verified/single-counter/proposal/ALLOCATOR_PROPOSALS.tsv) distinguish assignment at 00431f90, which passes const iterators to 0043212b, from reserve at 009b4d80, which passes mutable iterators to 009b2780. STLport 4.6.2 _vector.h lines 491–515 and _vector.c lines 50 and 95 support that protected member template. The old isolated 0043212b pick-any report compares its const specialization to the stale 009b2780 binding. The full stock check of 82 production objects reports 69 EQ, 116 EQ_AMBIG, 293 unreached NOADDR and no NEQ in both the frozen and proposed registries. The [independent allocator test](compatibility/card-value-assignment/verified/vector/direct/INPUTS.tsv) exercises assignment, self-assignment, reserve and both iterator types in 8,192 cases per order. The [guarded header additions](compatibility/card-value-assignment/verified/single-counter/header-replay/PATCHES.json) reproduce 24, 10 and 54 function bodies and their relocations for 0046ee98, 0046644c and the primary.

CDefinitionManager::LoadDef remains an explicit fixture for counting lookups. The string and current-manager globals are test data. The 39-byte CCardDef copy constructor is exercised by the supplementary driver only and has no independently assigned native entry. The ordinary five-byte CCardDef destructor transfer to 00430300 is distinct from the 33-byte native cleanup at 007d7950. It is unassigned and unreached in the primary. Neither is counted as an exact match. The receipts are conditional on local owners and preserve the original registry and diagnostic links.
