# Landing beh70_scaff (2026-12-09): three BEH68 scaffolding emitters become Option S thin rows of their Alloc TUs

Agent BEH70 (brief `pending/2026-12-06_alloc_factories/BRIEF_BEH70.md`, queue `PRIORITY beh70`), coordinator account A. Agent README: AGENT_README.md.

## Rows (6, same selves)
- 0x00EECEF0 / 0x00EEAEC0 / 0x00EE94A0 (the in-class ctors of CGlobal_ToggleTimeDisplayScript, CExpression_PickpocketScript and
  CExpression_FishScript) drop their placement-new scaffolding and `#include` their Alloc row's TU (0x00EED060 / 0x00EEB730 / 0x00EE9F00),
  which emits the ctor and the `??_G` as pick-any COMDATs at the retail addresses.
- 0x00EED090 / 0x00EEB760 / 0x00EE9F30 (`??_G`) are re-pointed from the ctor rows to the same Alloc TUs.
- No table, catalog, header or tracker change. 0x00739E20 (the 4th emitter) keeps its scaffolding: no row of retail's CModeBase unit emits it.

## Gates (coordinator, session_kit run_template)
- pre PASS (after beh70_scripts landed, as the agent expected); lander 6 landed, 0 held; multi-target 21 -> 21.
- tracker: exactly the 0 expected moves. pk --leaf: 0 leaf-referenced NEQ. Re-witness: 0 missing pairs. post PASS.
