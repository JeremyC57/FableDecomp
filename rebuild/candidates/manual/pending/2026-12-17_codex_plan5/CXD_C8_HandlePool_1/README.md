# CXD_C8_HandlePool_1

Base: 177260636818f5bc02de3393365be940dc8c0525

## Scope and checks

Fifteen checked CODEX decisions cover groups PKCHandleBasedMemoryPool, CStackOwner_00c287e0 and CHandleBasedMemoryPool_Methods. Fourteen were split_unknown and the destructor was standin. Its three exception cleanup records 012134a0, 012134ab and 012134b9 inherit the parent symbol under RP-1. The pending validator with binder coverage accepted all 15 decisions against 35 ledger lines. The decision reservation check returned RESERVED_OK. No decision is omitted. There are no staged files or header claims.

## Reason for decisions only

The class change includes the destructor at 00c287e0 and all three cleanup records. The destructor is shared. The physical cleanup row 012134a0 is in neither reservation list. The lane B pilot PILOT_CGROUPS.part2.tsv explicitly lists 012134a0 for 00c21d80 and 00c287e0 for 012b37fc. Rule 11 excludes an unlisted row another lane names in rows_touched. The suggested names leave the embedded failure handler and its table with their existing owner.

## Evidence

The owner-approved libpk name and offsets are in rebuild/include/libpk/PKCHandleBasedMemoryPool.h. The engine counterpart uses a different layout. Ego_r method spellings inform the descriptive names. DECISIONS.tsv gives the particular call, data layout or sibling for each one. I verified the following targets in retail Fable.exe with SHA-1 39fd416ba23a91a89713ec80c789f57ddb22e2c8.

| Witness | Target | Interpretation |
|---|---|---|
| 012b4098 slots 0, 1 and 2 | 00c28220, 00c29cd0, 00c29ce0 | MoveResource, CanMoveResource and ValidateResource |
| 00c224e8, 00c224fb, 00c2254e | 00c28ae0, 00c28240, 00c287e0 | Sound event set constructs, initializes and destroys its pool |
| 00c28243, 00c2880b | 00c27e60 | Both the initializer and destructor release the current buffer |
| 00c28523, 00c2852b | 00c27ea0, 00c27ef0 | Defragment creates and inserts a tail area |
| 00c27f8a, 00c27f96, 00c27fbd | 00c27f50 twice, 00c27ef0 | CombineAreas removes two free headers and reinserts one |
| 00c282f9, 00c2830f | 00c27f80 | Merge with each adjacent free area |
| 00c28b93, 00c28baf, 00c28bbc | 00c27fd0, 00c27f50, 00c28290 | InternalAllocate finds, removes and resizes the available area |
| 00c28896, 00c288a5, 00c288c7 | 00c28050, 00c28120, 00c286f0 | PartialDefragment obtains the largest area and checks whether to grow it |

## Application constraints

The g30 ReleaseBuffer attempt introduced a third spelling. Apply the new self together with both caller replacements at 00c28240 and 00c287e0. The g13 destructor attempt gained a reachable differing copy. Its replacement needs proof using the lifetime opt-in and the three actual cleanup entries. The existing binding at 00c22520 and its included cleanup rows must move together.

The initializer stores two long words and returns void. Change the local bool declaration used by 00c222d0 with the self, preserving its call and the existing initializer body. The 00c286f0 and 00c28870 translation units have local callee implementations. Check each for strong copies under the December 18 ruling before accepting a new home symbol.
