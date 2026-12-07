# runs/uCM (agent BEH32, 2026-12-06): T3 nf305, the three binders of 0x00661ED0 GetCombatManager -- READY (stands on HEAD alone)

Worktree HEAD ab10da5cb4. No header changed.

| address | change | grade |
|---|---|---|
| 0x008B0610 | port + respell: `?IsZoneValid@CCombatSequenceBase_Retail@@QAE_NXZ` (stand-in class) -> `?IsZoneValid@CCombatSequenceBase@@QBE_NXZ` (Ego_r 0x008EBB00 + FableWin 0x02A38530; the landed caller 0x006EB600 already binds it) on CCombatSequenceBase.h / CThingCreatureBase.h / CCombatManager.h; `Creature.GetCombatManager()` | RELOCATION_MATCH PASS strict headers + strict leaf (new test, PassPattern `008b0610_TEST PASS`) |
| 0x00856B10 | port + respell: `?Dest_val@@YIXPAX@Z` (made up, calling `?dv_h2_00661ed0@@YIXPAX@Z`) -> `?GetCombatManager@CCombatActionBase@@IAEAAVCCombatManager@@XZ` (Ego_r 0x008369D0 + FableWin 0x02829500; Ego_r order const 0x008369C0 / this = retail 0x00856B00 / 0x00856B10; the landed caller 0x008BF800 binds it; catalog already CCombatActionBase::GetCombatManager); `return PCreature->GetCombatManager();` | RELOCATION_MATCH PASS strict (new test, PassPattern `00856b10_TEST PASS`) |
| 0x0093E2D0 | R522-7 in place: the row-local `CThing::GetCombatManager()` pointer declaration removed, `CCombatManager& GetCombatManager();` added to the existing bodiless CThingCreatureBase declaration (NF438 form), the call through it with `.` | RELOCATION_MATCH PASS non-strict = HEAD (HEAD test) |

0x008B0610 recipe: written inline (`... GetDefenderZone(Target, Creature, GetFramesToPredictTargetPosition())`) VC7.1 loads the Creature reference
before the slot-16 call and keeps it in edi (DIFFER 49 v 47); with the frame count in a local first it loads Creature after the call into ecx
(push + `this`), as retail. 0x00856B10 opens the full CCombatActionBase branch with FABLE_RETAIL_KRAKEN_ROAR, as the CCreatureAction_* headers
document (that macro gates nothing else in rebuild/include).
Checks: pk 0 NEQ (HEAD: the same EQ/NEQ/NOADDR for 0x0093E2D0); relocation symbols (logs/relocs.txt) all PDB-set and DEF at their landed
rows, GetCombatManager -> 0x00661ED0 DEF in all three; GATE2 OK 2/3: 0x0093E2D0's local `??_7CIntelligentPointer@@6B@` has no retail vftable,
exactly as its HEAD object (pre-existing; the in-place rename does not touch it; its full port removes it).
land_check pre (no-claim, `T3PORT="008b0610:nf305 0093e2d0:nf305 00856b10:nf305"`): PASS.
Tables: TABLE_CHANGES deletes the three made-up lines of 0x00661ED0 (free / CThing pointer / dv_h2 stub; each witnessed only by its row
here). No derived add (the PDB pair is already bound, witness 0x006AA230). No relabel. EXPECTED_MOVES (trksim2): 0x00661ED0, 0x00856B10,
0x008B0610 split_fixable -> agree_pdb. Hand step: close T3 nf305 (T3_PORTED.tsv). Fallback if the line must wait for a full port of 0x0093E2D0: land 0x008B0610 / 0x00856B10
with their two deletes and moves; 0x0093E2D0, its delete and the 0x00661ED0 move wait. Grade logs: vland_s2.log (strict, the two ports), vland_n3.log (0x0093E2D0).
