# Landing DEF16 (2026-12-06): the `PRIORITY def17` respells (5 rows)

| record | rows | kind |
|---|---|---|
| this (d17) | 0x0067C020 / 0x0067C110 / 0x0067C200 `GFSerialiseMapBinaryIn<V, EOpinionReactionType>` off row-local map / traits / stream models onto engine/CPersistTraits.h `FABLE_RETAIL_GFSERIALISEMAPBINARYIN` (Ego_r + FableWin selves); 0x0067B820 descriptive `TransferBinary_0067b820` -> the one-argument `??$Transfer@VCReactionFrequencyTraitsArray@@@CPersistContext@@...`; 0x004ECD6B descriptive `WriteState_004ecd6b` -> its FableWin `??$GFSerialiseMapBinaryOut<...>` (one PDB set); add-only CReactionFrequencyTraitsArray.h `_CPERSISTTRAITS_..._BINARY` | port x5 |

Coordinator checks: header base unchanged since the agent's worktree (be10a8ecc9); 7 added lines inside a new `#ifdef` nothing defines.
land_check pre held 0x004ECD6B on T3 nf311's last 0x00679740 line, which names this row: closed by hand as this run is its fix
(T3_CLOSED.tsv); pre then PASS. Relabel 0x0067B820 / 0x004ECD6B; land 5, 0 held; TABLE_CHANGES 10 deletes. Tracker exactly 11 moves
(agree_pdb 33,493). One expected line corrected: the agent measured 0x004ECD6B -> catalog_standin without the relabel; with it the address
reads agree_pdb (EXPECTED_MOVES.tsv here; the agent's file kept as EXPECTED_MOVES_agent.tsv). pk 0 NEQ x5 (HEAD had 2 NEQ on each map row);
witness OK; 4 derived lines applied (TransferBinaryIn 0x0067AA40 and the three STLport `_Rb_tree::insert_unique` instances).
DEF15's NAME_FIXES `@3@` for 0x0067C020 / C110 was a typo: both PDBs and VC7.1 give `@4@`, as landed.

## Rulings on RULINGS_NEEDED.tsv
1. **The per-type `template<> __declspec(noinline) inline` traits specialisations are accepted** (the GOTCHAS 2026-11-24 nf349 recipe): they
   make each row's pick-any copies equal their owners'.
2. **stlport/fable_containers.h `_List_base` ctor opt-in without the null store is granted** to the next DEF agent for 0x0067BFB0 (held at
   one extra `mov dword [esp+8],0`). BEH20 also holds an add-only `_BITSET_CTOR` opt-in in that file: both apply as diffs to the main tree,
   never as whole-file copies; the coordinator merges them at landing.

Held: 0x0067BFB0 (draft in `agentDEF16/held/0067bfb0`). Follow-ups (`PRIORITY def18`): 0x0040EFB0's made-up self
(`...PAUCMemoryDataInputStreamReader@@PAM`; the PDB spelling is now bound by 0x0067C200); 0x004AB420 `~_List_base<CReactionMatch*>`
(descriptive-grade element type). Not run: the CWorld tier-1b rows, the 0x013B8A98 / 0x013B8AAC census, the quest-script rows.
Recipe warning: `gen/cmpfull.sh` drops lines ending in `0x0` and can hide an instruction; use cmpfn.sh or a grade (GOTCHAS).

Worktree HEAD at hand-back be10a8ecc9; landed on 08fb8bfc51.
