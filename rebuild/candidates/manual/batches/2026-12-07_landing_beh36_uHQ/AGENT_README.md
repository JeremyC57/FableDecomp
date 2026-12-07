# runs/uHQ (agent BEH36, 2026-12-07): 0x0095B280 CAIStateGroup_HoverHornetQueenTakeDamage::Update full port (binder of 0x006EDC50 / 0x0095CAC0 / 0x0097DA40) -- READY (one row; stands on HEAD alone)

| address | change | grade (overlay = HEADERS/) |
|---|---|---|
| 0x0095B280 | full port + self respell `?Update@CAIStateGroupHoverHornetQueenTakeDamageMethods@@QAEXXZ` (made-up class) -> `?Update@CAIStateGroup_HoverHornetQueenTakeDamage@@UAEXXZ` (Ego_r + FableWin; slot 12 of vftable 0x0128C7B4). The row-local CAIStateGroupBase / CThing / CCombatManager / CTCBoss / CWorld / CAIBrain / action models replaced by the shared headers: CAIStateGroup_HoverHornetQueenTakeDamage.h `_VIRTUAL_MODEL` (the landed 0x0095A3B0 configuration; target = EnemyCreatureBase PTargetThing +0x14), CAIStateGroupBase.h (GETCREATURE, GOTOBED_WORLD, COMBATPERFORMACTION), CAIBrain.h, CWorld.h (`_COMBATMANAGER`, static GetFrame), CCombatManager.h, CTCBoss.h (`_EFFECTS`), CThing.h GetTC (TCI_BOSS), the action preamble of uOB (CCombatActionBase.h PDB branch) and CCreatureAction_WaspQueenLashOutAttack.h `_VIRTUAL_MODEL` + new add-only `_CTOR`. | RELOCATION_MATCH PASS strict (new test) |

Bindings now PDB: `?RegisterCombatant@CCombatManager@@QAEXAAVCThingCreatureBase@@0_N@Z` (was PAVCThing@@0), `??0CCreatureAction_WaspQueenLashOutAttack@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z`
(was the made-up `CCreatureAction_DragonRoar(CThing*, CThing*)`: 0x0095CAC0 is the WaspQueenLashOutAttack ctor, its landed leaf; the hornet queen lashes out),
`?AIAction_CombatPerformActionAndWait@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@ABVCCombatActionBase@@_N@Z` (was a made-up Methods class).
TABLE_CHANGES (witness 0x0095B280): delete the RegisterCombatant PAVCThing@@0 line (0x0095B280 was its last emitter: beh35 uMB rewitness; 0x00962A90's PAVCThingAICreature
form is a separate line); replace DragonRoar -> the LashOutAttack spelling (0x0095CAC0 has no self_symbols row, so the line keeps it bound); delete the Methods AIAction line.
EXPECTED_MOVES (trksim2): 0x0095B280 rtti_identified -> agree_pdb; 0x0095CAC0 split_fixable -> agree_pdb. 0x006EDC50 stays split_fixable (binder 0x00962A90's
`PAVCThingAICreature@@PAVCThing@@` form: NAME_FIXES lead); 0x0097DA40 stays split_fixable (its self is the stand-in `QAEJPAVCCreatureActionBase@@_N@Z`, plus other made-up binders).
Checks: pk EQ=3 NEQ=0; vtgate2 GATE2 OK (no vftable emitted); relocation symbols (logs/relocs.txt): every `??` a reloc_bindings line, a landed self, or the replace line;
land_check pre (no-claim) PASS (no T3 line names the row); hdrcheck2 CCreatureAction_WaspQueenLashOutAttack.h CHANGED, default and every macro `=same`, static assert pinned
at line 35; includer proof 7 / 7 SAME. The header is in neither lane's set (BRIEF_DEF29's set: see uOB). Manifest / catalog already read CAIStateGroup_HoverHornetQueenTakeDamage::Update.
