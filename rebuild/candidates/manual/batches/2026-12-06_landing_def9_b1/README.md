# Landing DEF9 (2026-12-06): two CWorld rows, the CCombatActionBase virtuals, the SheatheTrophy port; sheatheG held

| record | rows | kind |
|---|---|---|
| this (b1 + b3) | 0x0062CA20 `CWorld::EAToggleViewHeroMode`, 0x0062B5B0 `CWorld::EACreatureUseObject` (new rows) | b3 with the add-only `FABLE_RETAIL_CTCACTIONUSEBASE_VSLOT29` (engine/CTCActionUseBase.h) |
| `..._def9_cab6` | 0x00856190, 0x008562D0, 0x008562E0, 0x008562F0, 0x00856300 CCombatActionBase virtuals (full signatures in Ego_r + FableWin) | ports onto existing opt-ins; closes four nf324 own-port lines |
| `..._def9_trophy` | 0x006DD980 SheatheTrophy port, thin Clone 0x006DFCE0 and `??_G` 0x006DF9B0 (relabel) | port; the made-up `v00` is gone; closes route4-identity 0x006DF9B0 |

Coordinator checks: the two overlays are add-only and unchanged at HEAD since the agent's base; their 120 landed includers preprocess
identically. b1 / b3: RELOCATION_MATCH under strict headers and strict leaf, objcheck9 0 problems, no binding change. cab6 / trophy:
land_check pre (PASS), land (8 landed, 0 held), post pk 0 NEQ, witness OK; tracker over the round exactly the 7 expected moves (agree_pdb
33,432; 0x008562F0 reaches split_fixable only: the stand-in line `?virtual_tgt@GS@@QAEDXZ`, witness 0x006F5700, still names it). Slot
reader (trophy): the Clone line applied; the `??_E` line is the weak alias of the bound `??_G` (one address, one name), not applied.
Each T3 line closed here names its own row in column 2 and is that address's only mention (T3_CLOSED.tsv).

## Rulings on RULINGS_NEEDED.tsv
1. **Copy-ctor declaration (trophy, `_COPYCTOR_DECL`): accepted.** FableWin.pdb names `??0CCreatureAction_SheatheItemToInventory@@QAE@ABV0@@Z`
   (one PDB set: proven), retail's Clone calls it out of line, and the sibling UnsheatheItemFromInventory copy ctor is declared the same way
   on two PDBs (NF273).
2. **Header grants:** `engine/CTCActionUseBase.h` (b3's overlay, landed here by the coordinator) and
   `engine/CCombatAction_GenericStrikeResponseBase.h` (the 0x006F5700 port that removes 0x008562F0's second name) go to the def lane.
3. **Global 0x01375751:** Ego_d's `?GUsePCProjectileWeaponThirdPersonAimingMode@NGlobalConsole@@3_NA` is a one-PDB name: proven; bind it in the
   run that lands 0x0062D190 (its only reader).
4. **T3 releases:** done for cab6 / trophy as listed; sheatheG's route4-identity line stays open with the row.
5. **sheatheG (0x006A08F0 `??_G`): held, to land with its owner fix.** The landed owners 0x0069FFD0 / 0x0069EF80 emit a 43-byte `??_G` copy
   that would read NEQ at that table address once it carries the name (NF532-4; retail's is 96 bytes). One unit: the owner TUs instantiate
   the implicit dtor (so their copy is the 96-byte one) plus the respell, landing together.
- 0x0062D190 (b2) stays held: one byte (register `al` v `dl` on the 0x01375751 load), 14 spellings tried (AGENT_NOTES.md).
