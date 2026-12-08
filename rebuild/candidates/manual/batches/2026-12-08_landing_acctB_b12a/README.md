# B12A landing, 2026-12-08 (Account B): 0x00D2D1A0 NScript::CQ_EndGameFocalSitesScript::CBattleMinion::Main

RELOCATION_MATCH 620 + `00d2d1a0_TEST PASS` on cl 13.10.3077 (strict headers). The test is park50's 585-scenario fixture folded into one
file; it fails to link without the row object, so it runs the row. Route: `NOTES_00d2d1a0.md`.

- **What made it match:** park50 (`pending/2026-12-02_park50`) already had the exact primary. Its spawned-function deleting destructor came out
  30 B against retail's 40 B at 0x00D2D6D0; removing the row's explicit instantiation of the `CSpawnedFunc1` template fixed it. Two dead
  pragma regions removed (every COMDAT byte-identical without them).
- **Headers (add-only, default path unchanged by hdrcheck2, 0 pinned asserts):** park50's six patches re-applied to today's headers under
  `FABLE_RETAIL_BATTLE_MINION_MEMBERS` / `FABLE_RETAIL_END_GAME_BATTLE_MINION_PASS29` (row) and `..._TEST_DECLS` (test only):
  CIsThingAlive.h, CQ_EndGameFocalSitesScript.h, CScriptGameResourceObjectBase.h, CScriptGameResourceObjectScriptedThingBase.h,
  CScriptThing.h, CSpawnedFunc1.h. Each block measured necessary: `HEADERS_00d2d1a0.md`.
- **Pick-any: landed as debt under the identical-HEAD-copy exception (EXTRA_RULES 2026-11-24).** `??1CIsThingAlive` (14 B v retail 84 B at
  0x00E241B0) and the vtable-reached `??_GCIsThingAlive` (39 B v 45 B at 0x00CDF160) are object-identical to the copies landed 0x00DA7830
  and 0x00DA7D30 already emit (1); park50's PROFILES.tsv is the committed record that no copy-EQ text keeps the leaf (2); every other copy
  the row's vtables reach equals retail under pickany_vs_retail.py and pk.py (3); the row carries a `// Pick-any:` note and A is asked
  (COORDINATION_LOG 2026-12-08) to list 0x00D2D1A0 as an emitter on those two copies' T3 lines (4).
- Helper scripts B12A wrote (object compare only, no grading): `tools/` (cc.py, cmpcopy.py, vtslots.py, fwcalls.py).
