# Landing BEH22 (2026-12-06): the CThingGameObject::WorldUpdate group (rsW) and ~CThingVillage with its scalar deleting destructor (held_rsVd)

| record | rows | kind |
|---|---|---|
| this (rsW) | 0x00838BA0 `?WorldUpdate@CThingGameObject@@UAE_NXZ` (was the made-up `CThingCreatureBase::EditWorldUpdate`) and its slot-19 overrides 0x0083B9E0 / 0x0083D060 / 0x0083D700 (`?WorldUpdate@<Class>@@UAE_NXZ`, Ego_r + FableWin, classes from the retail vftables); add-only CThingGameObject.h `_UPDATESTANDINGONTHING`, CThingHolySite.h / CThingMarker.h / CThingPhysicalSwitch.h `_WORLDUPDATE`; TABLE_CHANGES 2 replaces (0x006A6880 -> CThingPhysical::WorldUpdate, 0x00838AA0 -> UpdateStandingOnThing), 3 deletes (made-up GetState lines) | port x4 |
| `..._beh22_held_rsVd` | 0x0083B390 `??1CThingVillage@@UAE@XZ` and thin `??_GCThingVillage@@UAEPAXI@Z` 0x00529A40 (of the ctor row 0x005299C0); TABLE_CHANGES add the dtor binding, delete the made-up `?g_vtbl@@3HA` at 0x012451BC | R-LINKORDER-1 |

Coordinator checks: header bases unchanged since the agent's worktree (1897f50bb3); every diff add-only (29 lines, 0 removed); BEH22's
includer proof 1,762, 0 DIFF. T3 nf315 / nf386 (0x00838BA0) closed by hand as rsW's port; after landing, 0x006A6880 carries only its PDB
binding, so nf303's 0x006A6880 line closed too (T3_CLOSED.tsv, 3 lines). land_check pre PASS x2; land 6, 0 held. Tracker exactly the 9
expected moves (agree_pdb 33,523). pk: rsW 0 NEQ; held_rsVd shows the recorded DEBT copy (0x0083B390's 34-byte `??_GCThingVillage`, NEQ
v retail's 28-byte ctor-TU copy, leafref n, reach n) and two equal-length EQ_AMBIG `??0CIntelligentPointer<CThing>` lines (R-WFB1-AMBIG).
Witness OK x2; no derived line applied (`??_E` only).

## R-LINKORDER-1 (beh21 ruling 1 satisfied)
held_rsVd's AGENT_README.md carries the four-condition record with retail evidence (`evidence/`: disassembly mnemonics, the retail
vftable slot, the whole-image reference scan, the COFF definer census and a real VC7.1 link showing the dtor object adds 0 LNK2005), and
DEBT.tsv lists the one NEQ copy. Both rows land together as ruled. BEH22's graded text for 0x0083B390 now uses exactly the ctor row's
opt-in set (dtor bytes unchanged); the discarded copy is 34 bytes (it calls `??3CThing@@KIXPAX@Z`), not the 36 ruling 1 quoted.

Held: the 0x004C9030 unit (stage/u4C9030 in the BEH22 workspace): rsC + rsPC re-measured at HEAD (3 RELOCATION_MATCH, pk 0, GATE2 OK) with a
corrected TABLE_CHANGES_draft (HEAD binds `??0CThing@@QAE@K@Z` at 0x004C9030 from both 0x005296B0 and 0x008385B0, so the QAE delete is
right only if 0x008385B0 lands in the same landing); still open: 0x00838530 CThingNoise ctor + CThingNoise.h `_OVERRIDES` (slots 8, 19,
36), thin `??_GCThingNoise` 0x00838740, 0x008385B0 CThingNoise::Create (GetComponents onto CThing.h), nf310's ~CThing binders
0x00836A50 / 0x004CD3E0 / 0x00838740 / 0x006A5D50. None of T3 nf437's seven rows closes yet.

Worktree HEAD at hand-back 1897f50bb3; landed on 1897f50bb3.
