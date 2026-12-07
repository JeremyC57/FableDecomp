# Landing DEF42 (2026-12-07): the BEH lane's mem_fun1_t / bind2nd opt-ins (hb), 0x005BF9E3's TU (tc), 0x00621A20 (tq), the vector<NInventory::CItem> `??_G` (vg)

Landing order hb, tc, tq, vg (4 rows plus one header-only run).

| record | rows | kind |
|---|---|---|
| `..._def42_hb` | header only: stlport/fable_containers.h gains add-only `FABLE_RETAIL_STLP_MEM_FUN1_PTR` and `FABLE_RETAIL_STLP_BIND2ND` (the latter includes the STLport-original member_binders.h); for the BEH lane's 0x00525CD0 | header |
| this (tc) | 0x005BF9E3 InitialActivate, full port onto NInventory_CTCInventoryBase.h (OnSerialise's macro set; HEADER_POLICY at HEAD), and 0x005C29CE Reset onto the shared CItem / vector (its truncated `// Leaf:` fixed); selves unchanged | port |
| `..._def42_tq` | 0x00621A20: one `template<> vector<NInventory::CItem>::~vector();` declaration; T3 nf416 (its debt line) retired | port |
| `..._def42_vg` | 0x005C1F03 from the made-up free `?CLandscapeBackgroundPatch_ScalarDeletingDestructor@@` to FableWin's `??_G` of `vector<NInventory::CItem>` (one PDB); DEF41's held run, re-gated; T3 nf303 re-keyed (R42-1) | respell |

## Rulings
1. **R42-1, accepted:** T3 nf303 is re-keyed from 0x005C1F03 (landed here by vg) to 0x005BFAC6 ConfiscateAllItemsOfType. 0x005BFAC6 is
   the first unported `??1CItemVector` emitter and the table witness for that spelling. The agent's old and new lines are in
   `..._def42_vg/T3_REKEY_*.tsv`. The coordinator retired nf416's line by exact content.
2. **R41-1 is met:** tc rebuilds 0x005BF9E3's TU so that its pick-any `vector<NInventory::CItem>` copies match retail. NEQ copies drop from
   4 to 0 there and from 2 to 0 in 0x005C29CE. vg therefore lands with no newly NEQ object anywhere: the agent's census of 1,703 landed rows
   found every `??_G vector<CItem>` copy symeq-identical to vg's leaf. F40-1, F41-1 and F41-2 are resolved (F42-3).
3. **R42-2, listed debt:** tq's post pk gate failed on one copy. The leaf-referenced pick-any `__destroy_aux<CCategory*>` at 0x005C2A8E reads
   NEQ before and after tq. HEAD's copy is 101 against retail's 27; tq's is 67. The copy is not new, not newly NEQ, and listed as
   pre-existing in F42-1, but the gate's debt rule wants an identical copy. It is accepted as listed debt with the other four F42-1 copies
   (`..._def42_tq/UNEXPECTED_pk.txt`). The NEQ count in 0x00621A20 drops from 8 to 5. tq's witness ran alone and passed.

## Coordinator checks
fable_containers.h is unchanged since the agent's worktree, and the change is add-only (26 lines). The agent's hdrcheck2 was `=same` on
default and all 255 existing macros, and its includer compare was 0 DIFF over 24,969 landed files. land_check pre PASS x4; land 0 + 2 + 1 +
1, 0 held. pk OK on hb / tc / vg; tq as ruling 3. Witness OK on all four. No derived lines.

Tracker: exactly the one expected move, 0x005C1F03 standin to agree_pdb. agree_pdb is now 33,946.

## For the BEH lane
To use the new opt-ins, define `FABLE_RETAIL_STLP_MEM_FUN_PTR`, `FABLE_RETAIL_STLP_MEM_FUN1_PTR`, `FABLE_RETAIL_STLP_BIND2ND` and
`FABLE_RETAIL_STLP_FOR_EACH_BODY` (fable_algorithm.h), then use `std::for_each` / `std::mem_fun` / `std::bind2nd`.

The agent's probe swapped the landed 0x00525CD0's local functors for these. It compiled to retail's 69 instructions, and the gained
`for_each<…binder2nd…>` copy reads EQ at 0x00528720. That proves the functors only; the vector and CThing header port is still the BEH lane's.

## Open (`PRIORITY def43`)
- The `??1CItemVector` emitter chain: 0x005C2996, 0x005BF9B5, 0x005BFA69 (`IBE`), then 0x005BFAC6 / 0x005BFC90, then 0x005BF77D /
  0x005C99BE / 0x005C00A0. nf303 retires with the last.
- DEF41's other NAME_FIXES.
- F42-1 / F42-2.
- The nf308 primary bases.
- The narrow rows' full header ports.
- Campaign runs 4-5.
- 0x0062A180 + the CWorld rows.
- 0x0057A28B.
