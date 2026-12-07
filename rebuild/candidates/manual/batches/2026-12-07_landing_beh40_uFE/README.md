# Landing BEH40 (2026-12-07): uFE (the for_each family on CCombatActionBase_STLHelpers.h) and uSS (SummonerSummon ctor / Update)

| record | rows | kind |
|---|---|---|
| this (uFE) | new shared header engine/CCombatActionBase_STLHelpers.h (the Dinkumware `std::_List_val` / `std::_List_const_iterator` spelling models, the for_each declaration, the anonymous-namespace functor CGetActiveStrikeEventThatIsFirstToFinish, the inline const GetPActiveStrikeEvent behind an opt-in); add-only CCombatActionBase.h `FABLE_RETAIL_COMBAT_STRIKE_EVENT_ISACTIVE`; 0x0085A960 self ported and respelt to FableWin 0x0282EE40's `_List_const_iterator` for_each (one PDB set); binders 0x00856F80 / 0x00856F00 / 0x00856FE0 / 0x00857070 / 0x008570D0 / 0x00857150 ported off the made-up iterator forms; 0x00857D10's row-local models moved onto the header; 2 deletes | port x8 |
| `..._beh40_uSS` | 0x008CBCF0 CCreatureAction_SummonerSummonInto ctor ported and respelt to the PDB reference form on the new engine/CCreatureAction_SummonerSummonInto.h; 0x0096E610 CAIStateGroup_SummonerSummon::Update ported off the made-up `_Methods` wrapper (add-only `_UPDATE`); 1 replace, 1 delete (one of 0x0097DA40's six made-up forms); T3 nf319 / nf322 / nF325 0x0096E610 closed (`T3_CLOSED.tsv`: they asked for exactly this body port) | port x2 |

## Rulings
1. **The 0x0085A9C0 twin stays held:** its FableWin spelling needs the Dinkumware one-parameter `std::_List_iterator`, which cannot be declared
   beside STLport's two-parameter template in the same TU. It waits for a plain-C++ route that keeps retail's spelling.
2. **No binding line per `?A0x` hash:** the hash follows the build path and the PDB line already covers the emitters.
3. **The three T3 lines on 0x0096E610 closed** with uSS.
4. **New headers** CCombatActionBase_STLHelpers.h and CCreatureAction_SummonerSummonInto.h join the BEH set.

## Coordinator checks
Header bases unchanged since the agent's worktree (1522a84cbc); hdrcheck2 `=same`, includer proofs 1,075 / 1,075 and 5 / 5. land_check pre
PASS x2; uSS land 2, 0 held. uFE's first land landed 7 and held 0x0085A960: its Leaf carried the full build-path `?A0x` hash, and the
lander accepts only the prefix form ending at `?A0x` (GOTCHAS, landing nf365 g2). The coordinator re-landed it alone with the prefix Leaf
(`rerun_0085a960/`, 1 landed); its status is agree_std (the prefix self cannot equal FableWin's hashed spelling), not the agree_pdb the
agent measured. pk 0 NEQ on all 10. Witness OK; uSS derived 4 slot lines, slotscreen kept 3, applied. Tracker exactly the 3 expected moves
(0x0085A960 to agree_std; 0x008CBCF0 / 0x0096E610 to agree_pdb); agree_pdb 33,715.

## Open (`PRIORITY beh41`)
The five remaining 0x0097DA40 made-up forms (callee ports first) and the 0x00859A20 callers; 0x008CC410 / 0x008C9410 and the three
SummonerSummonInto rows onto the new header; the SetKiller + OnDie unit; 0x009212C0 / 0x0093D180; the pool (57).
