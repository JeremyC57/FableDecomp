# Landing BEH12 (2026-12-06): five Allocs on the new virtual models, six thin `??_G` / `??1` rows, four CleanHouse / Clean / LightWorkCandle respells

| record | rows | kind |
|---|---|---|
| `..._beh12_rsG` | 0x008FEB97, 0x008FF271, 0x008FF36F, 0x00900A51, 0x00902885 (`??_G`), 0x00900A2E `??1CAIStateGroup_MinionBehaviourCrowdBase@@UAE@XZ` (one PDB) | thin rows on landed Alloc TUs (+ relabel, 2 table deletes) |
| `..._beh12_rsA` | 0x00917AF0 CleanHouse::InitStateGroup, 0x00946630 LightWorkCandle::ShouldBeLit (ports onto landed `_VIRTUAL_MODEL`s), 0x00917A10 Clean::IsRunnable (access), binder 0x00917B50 | 2 ports, 2 renames |
| this (b1 + b2) | Allocs 0x00902E99 EatAtHome, 0x00902D71 MinionSitOnSeat, 0x008FFF34 CleanWork, 0x00902532 LightWorkCandle, 0x008FFEF4 CleanHouse | new rows (R1 implicit ctors); add-only opt-ins EatAtHome.h `_ALLOC_DECLS`, Clean.h `_CTOR`, CleanHouse.h `_ALLOC_DECLS`, LightHomeCandle.h `_REAL_PCANDLE` |

Coordinator checks: the four headers are add-only and unchanged at HEAD since the agent's base; their 15 landed includers preprocess
identically. rsG / rsA: land_check pre PASS, land (10, 0 held), tracker over the round exactly the 9 expected moves (agree_pdb 33,441).
- rsG pk: the `??0?$CIntelligentPointer<CThing>` findings are equal-length EQ_AMBIG reads (R-WFB1-AMBIG); the NEQ `??_G?$CIntelligentPointer<CThing>` /
  `<const CThing>` copies (28 v 30, table addresses 0x004A9710 / 0x0048A4F0) are byte-identical in every thin row and in each included
  landed owner Alloc object (0x00901F0D, 0x0090215C, 0x009021F9, 0x00902E3B: COMDAT hash b6cfbdc43d77 in all ten objects), so the NF532-4
  waiver applies.
- rsA: the rename-only stage flags 0x00946630 because its self is unchanged (already the PDB spelling, the stand-in was a table helper) while
  its object changes; it is a port (R522-7) and takes the full gates, which it passes (strict RELOCATION_MATCH, pk 0 NEQ, no `??_7`).
  0x00917A10 / 0x00917B50 grade HEADER_POLICY under strict headers before and after (RN-DEF3-3).
- Slot reader (rsG): the hand line `??1CAIStateGroup_MinionBehaviourCrowdBase@@UAE@XZ` and 2 slot lines (MinionSitAtWork GetPOwnerObject /
  IsStateGroupStillValid) applied; 4 `??_E` lines are weak aliases of bound `??_G`s (not applied); 0x008FF29F's stand-in is queued.
- b1 / b2: RELOCATION_MATCH under strict headers and strict leaf, objcheck9 0 problems (every emitted `??_7`, including the first use of
  the EatAtHome / Clean / CleanHouse virtual models), no binding change.

## Rulings on RULINGS_NEEDED.tsv
1. **rsC (0x004C9030 access rename): held** for the CThing unit: its two QAE binders (0x005296B0, 0x008385B0) still spell the old form and its
   row-local `??_7CThing` is what the unit ports; it lands there with them.
2. **GameMaster Alloc 0x009025C7:** waits for 0x0094C850's T3 port (nf423 / nf305). Confirmed.
3. **MinionSitOutside Alloc 0x00902D95:** waits for 0x00939060's T3 port (access4 / nf317). Confirmed.
