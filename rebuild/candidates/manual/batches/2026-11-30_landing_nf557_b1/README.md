# NF557 landing (2026-11-30): three CGameScriptInterface NAME_FIXES and 14 slot-named engine rows

The hand-back is in `pending/2026-11-30_nf557_handback/`. Rulings NF557-1..3 are in BRIEF_NF_BATCH.md. Batches: `_b1/` (this one) and
`../2026-11-30_landing_nf557_b2/`. 17 rows; agree_pdb 32,497 -> 32,515 (18 moves: 17 rows plus 0x00BD7110; 0x0064F7FC and 0x00643F79
narrow split_unknown -> split_fixable). Landed with `land_all.sh` against NF555's post rec dump, then stages re-run by hand (below).

## Runs
- **B1 (3 rows, NAME_FIXES from the NF553-1 rerun):** each landed row defined its neighbour's proven name.
  - 0x00891AC0 -> AddQuestInfoBar; its callee 0x0064F7FC respelled AddCounter(CTimer) -> AddBar (TABLE replace).
  - 0x00891BB0 -> UpdateQuestInfoTimer; its callee placeholder `UpdateTick_00643f79` -> `?UpdateTimer@CDrawQuestInfo@NPlayerGui@@QAEXJM@Z`
    (TABLE replace; Ego_r's UpdateQuestInfoTimer calls the same 3-byte `ret 8` stub; nothing else is bound to 0x00643F79).
  - 0x00890040 -> SetEnvironmentThemeWeightAllInternals, calling the proven SetThemeWeight 0x006B3600.
  - The callees' own selves are header lane (F557-1 / F557-2, NF557-1 / NF557-2).
- **B2 (14 rows):** CEngine (4), CEngineInternalPrimitiveParticleGroup (2), CEngineLightingManager, and the CEnginePrimitiveManager*
  CreateInternalPrimitive / RenderSubPrimitive rows, each moved onto its engine header's virtual declaration (NF554-1 amended: own
  `ret N` plus the NF542-2 callee check; the coordinator reproduced 0x00BAA820 and leaf 0x00B24000 with pe.py).
  0x00BD7A00 now calls 0x00BD7110's own self, which closes it (T3 nf374 2975 closed).

## At landing
- **Missing table line:** B2's rederive showed GONE + NEWPAIR for 0x00BD7A00 -> 0x00BD7110 but TABLE_CHANGES was empty; the coordinator
  added the replace (in `_b2/TABLE_CHANGES.tsv`; dry run 0 misses).
- **Pulled (2): 0x00BD27F0 / 0x00BA6EF0 (GetSupportedTypes).** Each gains a NEQ pick-any `?push_back@?$vector@J...` copy at table
  address 0x00485FF3, whose own definition is pick-any too (NF532-4). Restored to HEAD with the InsertGrow witness (0x00BA6EF0) and
  without NF557's HAND rewitness. Fix for a later pool: compile their push_back as the 0x00485FF3 TU does.
- T3: nf374 2975 closed into `naming/T3_CLOSED_NF557.tsv`; nf303 711 / 675 / 605, nf374 2972, nf301 492, nf304 1023 pulled and restored.

## Not landed (from the hand-back)
- 0x008A03F0 (virtual-class-move pilot): held, 201 B v 206; needs F557-6 (a)-(c).
- Header lane: 0x00B481E0 (F557-4), 0x00BABF70 (F557-5); 0x00643F79 / 0x0064F7FC selves (F557-1 / F557-2).
