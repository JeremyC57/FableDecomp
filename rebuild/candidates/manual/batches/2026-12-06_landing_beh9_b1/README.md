# Landing BEH9 b1 (2026-12-06): the four Hover Allocs held by ruling 9

0x0090295A HoverWander, 0x009029C6 HoverKeepInArea, 0x0090297E HoverAttack, 0x009029EA HoverAttackArea: RELOCATION_MATCH under strict
headers and strict leaf, test PASS, no second spelling. These were held at the BEH8 landing (`2026-12-06_landing_beh8_b1`, ruling 9): the
emitted `??_7CAIStateGroup_EnemyCreatureBase@@6B@` pointed slot 20 at a non-pure `IsCombatStateGroup` no table has.

Fix: `FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_PURE_ISCOMBATSTATEGROUP` (add-only, `_VSLOTS` branch) declares
`protected: virtual bool IsCombatStateGroup() const = 0;` (Ego_r + FableWin: protected pure). Both emitted base vftables now relocate slot 20 to
`__purecall`, as retail 0x0128B8BC / 0x0128A1DC do.

Coordinator checks: the three BEH9 overlay headers (this one plus MazeRangedCombat / MinionBehaviourCrowdBase for b3) are unchanged at HEAD
since the agent's base and remove no line; their 73 includers (direct + one header level) preprocess identically with and without them.
Object check (`objcheck9.py`): leaf defined and PDB; every undefined external and every `.rdata` relocation target is a PDB-set, bound or
landed name or `??_G` / `??_E` / `??_R` / a CRT `_` symbol: 0 problems on 4 rows.
