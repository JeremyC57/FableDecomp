# wfr3 landing (2026-12-01): F-WB1-THINGMGR re-port, 2 rows

Workflow wfr3 (naming-queue round). The wfr1 verifier blocked this unit because 0x0051DF80 kept a row-local ThingLList and
CThingManager; the re-port puts it on `engine/ThingLList.h` and `engine/CThingManager.h`.

- Header: `engine/CThingManager.h` opt-in `FABLE_RETAIL_CTHINGMANAGER_ADDTORENDERLIST` declares `void AddToRenderList(CThing&)` and,
  under the same macro, types the member as `ThingLList RenderList;` with HEAD's `unsigned long RenderList[2];` under `#else` (body
  change with every includer proven, RHP14-1).
- Rows: 0x0051DF80 `CThingManager::AddToRenderList` (MATCH, leaf raw-equal 81 / 81), 0x004C7AC0 `CThing::AddToRenderList` (the last
  wfb1 baked-address row of this item: the typed-in 0x013B8A1C becomes a DIR32 to `CThing::PCurrentThingManager`; purity genuine).
- Gates: land_all pre / land / tracker (exactly the 1 expected move, 0x0051DF80 split_unknown -> split_fixable) / pk / witness all OK.
- Debt: 0x0051DF80 stays split_fixable until binder 0x004C97B0 respells (RN-WH4B-TM-1 no: its leaf-referenced NEQ copy at 0x004CC290
  must read EQ first, F-WH4B-TM-1); both tests are unchanged standalone models (R-WFB1-TEST).
- T3 nf415 line `0x004C7AC0` closed (`naming/T3_CLOSED_WFR1.tsv`); HOLDS line for 0x0051DF80 retired. Hand-back:
  `pending/2026-12-01_wfr3_handback/THINGMGR/`.
