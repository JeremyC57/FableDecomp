# runs/uVE (agent BEH37, 2026-12-07): 0x00962A90 CAIStateGroup_VersusEnemyBase::OnActivate port (moves 0x006EDC50) -- READY

| address | change | grade |
|---|---|---|
| 0x00962A90 | full port: row-local CThingAICreature / CCombatManager / CWorld / CBaseIntelligentPointer / CAIBrain / CAIStateGroupBase models -> shared headers (the landed 0x009547D0 preamble + CAIStateGroup_VersusEnemyBase.h + ThingAlive.h); binds `?RegisterCombatant@CCombatManager@@QAEXAAVCThingCreatureBase@@0_N@Z` (Ego_r + FableWin, bound witness 0x009540F0); IsInMeleeAsAttacker, GetWorld, inline GetCreature / GetCombatManager / IS_THING_ALIVE; new add-only opt-in `FABLE_RETAIL_CAISTATEGROUP_VERSUSENEMYBASE_ONACTIVATE` (slot 2 override, ?OnActivate@CAIStateGroup_VersusEnemyBase@@UAEXXZ, both PDBs). Self unchanged. | RELOCATION_MATCH PASS strict headers + strict leaf (HEAD test) |

TABLE_CHANGES: delete the row-local `?RegisterCombatant@CCombatManager@@QAEXPAVCThingAICreature@@PAVCThing@@_N@Z` (census: every one of the 23 retail callers of 0x006EDC50 (callsites.py) checked; all others declare or include the reference form; only 0x00962A90 emitted the pointer form).
EXPECTED_MOVES: 0x006EDC50 split_fixable -> agree_pdb. pk EQ=1 NEQ=0; vtgate2 1/1 OK; xcheck OK (every relocation a PDB name, bound, landed self). land_check pre (no-claim) PASS.
hdrcheck2: CAIStateGroup_VersusEnemyBase.h CHANGED, default and every pre-existing macro `=same`; asserts already pinned; includer proof 8 / 8 SAME. In BEH's set (`engine/CAIStateGroup*.h`).
