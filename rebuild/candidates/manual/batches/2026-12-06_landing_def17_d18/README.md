# Landing DEF17 (2026-12-06): the `PRIORITY def18` list rows (d18) and the 0x013B8A98 / 0x013B8AAC emitter census (c1)

| record | rows | kind |
|---|---|---|
| this (d18) | 0x0067BFB0 descriptive `TransferReactionMatchList_0067bfb0` -> the one-argument `??$Transfer@V?$list@PAVCReactionMatch@@...@CPersistContext@@QAEXAAV?$list@...@Z` on the shared body, released by the granted add-only stlport/fable_containers.h `FABLE_RETAIL_STLP_LIST_BASE_CTOR_NO_NULL_STORE`; 0x004AB420 made-up `??1?$list@UT_004ab420@@...` -> `??1?$_List_base@PAVCReactionMatch@@V?$allocator@PAVCReactionMatch@@@std@@@std@@QAE@XZ` (explicit instantiation, the 0x0042ABCA form) | port x2 |
| `c1_census/` | 53 landed emitters compiled; the spelling each emits for 0x013B8A98 / 0x013B8AAC (CENSUS.tsv, SPELLINGS.txt, RETAIL_XREFS.tsv). Lands nothing. | census |

Coordinator checks: fable_containers.h base unchanged since the agent's worktree (81d9989781); its unified diff (11 added lines inside the new
`#if defined` block, 0 removed) applied with `git apply` and equals the agent's overlay; DEF17's preprocess compare of 22,511 landed
includers, 0 differ. land_check pre PASS; relabel 2; land 2, 0 held; TABLE_CHANGES 2 deletes; HAND_TABLE_CHANGES rewitness
`??1CReactionMatchList@@QAE@XZ` -> 0x004AB420 from 0x0067BFB0 to 0x004AC800 (which still emits it); 1 derived line applied
(TransferBinaryIn for the list), 2 not (conflicts, below). Tracker exactly 3 moves (agree_pdb 33,498): 0x0067BFB0 standin -> agree_std,
0x006782B0 split_fixable -> agree_pdb, 0x00678250 split_unknown -> agree_std. One expected line corrected: the agent measured 0x00678250
-> split_fixable with all three derived lines applied; its TransferBinaryOut line conflicts with the address's made-up self, so it was not
applied and the address reads agree_std (agent file kept as EXPECTED_MOVES_agent.tsv). pk 0 NEQ x2; witness OK. T3 nf374 line 0x006782B0
(binder 0x0067BFB0) closed (T3_CLOSED.tsv).

## Rulings on RULINGS_NEEDED.tsv
1. **The `_M_create_head` helper is accepted** as shared-header scaffolding (the gdtor / DestroyOne / placement-new precedent): it is no
   retail address's name, its 16-byte pick-any COMDAT is unreferenced, and the row's bytes match retail (38 v 38).
2. **0x0040EFB0 (runs/d18b) stays held.** T3 nf300 is a family unit, all or nothing, and the self respell moves no status (it stays
   split_fixable while 0x00464D23 binds the reader stand-in). It lands with the nf300 family.
- 0x004AB420's element type has two sources (Ego_r's `list<CReactionMatch *> Reactions` at the ~COpinionReactionManager call site and
  0x0067BFB0's PDB-named Transfer): no descriptive line.

Follow-ups (`PRIORITY def19`): 0x00678250's made-up self (its PDB TransferBinaryOut spelling is the conflict above); 0x004AC800
~COpinionReactionManager port (engine/COpinionReactionManager.h granted) so 0x004AB420 keeps one spelling; 0x00464D23's reader stand-in.
Held: 0x0062AE50 (132 v 126, register choice), 0x0062B8E0 / 0x0062BB70 (T3 nf423), 0x0062CBB0 (CThing-family headers + GetRandom),
0x0062D190; not run: 0x0062A180, quest-script rows. Campaign 0x013B8A98: run 2 next (use the retail scan, not a token grep).

Worktree HEAD at hand-back 81d9989781; landed on d396ea8614.
