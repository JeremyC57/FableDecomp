# runs/uMB (agent BEH35, 2026-12-07): 0x0093E5E0 / 0x0096EE90 ported to bind IsAbleToStrafe (T3 nf296 line 348, unit 4) + two callee access respells -- READY (one unit; stands on HEAD alone; disjoint from uSC)

| address | change | grade (overlay = HEADERS/) |
|---|---|---|
| 0x0093E5E0 | `?Update@CAIStateGroup_MeleeCombatNearby2@@MAEXXZ` full port: row-local CThing (made-up `?IsInCombatMode@CThing@@QAE_NXZ`) / CThingCreatureBase / CTCPerceiveThing / CCombatManager / CWorld / CAIBrain / CAIStateGroupBase / MeleeCombatNearbyBase models -> engine/CAIStateGroup_MeleeCombatNearby2.h (new add-only `FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBY2`, needs `_MELEECOMBATNEARBY_MOVE`) + the 0x0093E2D0 (BEH33) header set; binds `?IsAbleToStrafe@CThingCreatureBase@@QBE_NXZ` (0x006621A0, `_GROUP_ACTION_FACING`), RegisterCombatant by reference, the inline private GetCombatManager (Ego_r + FableWin) | RELOCATION_MATCH PASS strict (HEAD test: an abstract simulation with no callee names) |
| 0x0096EE90 | `?Update@CAIStateGroup_MeleeCombatNearby@@MAEXXZ` full port onto CAIStateGroup_MeleeCombatNearby.h (`_MOVE` class), CAIStateGroupBase.h (`_AIACTIONS`), NCreatureMode.h (`_ISABLETOMOVE` + new add-only `_REMOVEMOVEMENTBLOCKINGMODES`); binds IsAbleToStrafe, `?IsAbleToMove@NCreatureMode@@YI_NABVCThing@@@Z`, `?RemoveMovementBlockingModes@NCreatureMode@@YIXAAVCThing@@@Z` (were the made-up global pointer forms) | RELOCATION_MATCH PASS strict (new test) |
| 0x0093D140 | port + access respell `?UpdateCurrentAction@CAIStateGroup_MeleeCombatNearbyBase@@QAEXXZ` -> `...@@IAEXXZ` (Ego_r 0x00960EE0 + FableWin 0x02B8F820, protected) onto CAIStateGroup_MeleeCombatNearbyBase.h `_MOVE` + CThingCreatureBase.h (`_ACTIONQUERY`, `_FREETOFINISH`, `_FINISHACTION`) | RELOCATION_MATCH PASS strict (HEAD test) |
| 0x0093D180 | R522-7 in place: `?ShouldGoStraightIntoStrafe@CAIStateGroup_MeleeCombatNearbyBase@@QAE_NXZ` -> `...@@IBE_NXZ` (Ego_r 0x00960F20 + FableWin 0x02B8F890, protected const): `protected:` + `const` on the row-local declaration and definition, nothing else | RELOCATION_MATCH PASS, strict leaf, headers non-strict as HEAD (row-local model; a full port of its XY float math was not attempted: debt) |

Why the callee respells ride here: the ported binders emit the PDB (protected) spellings of 0x0093D140 / 0x0093D180, whose selves were `QAE`; without them the
two would go agree_unverified -> split. Both callees' only reloc_bindings witness is 0x0093E5E0 (0x0096EE90 also calls them).
Checks: pk 0x0093E5E0 EQ=4 NEQ=0 NOADDR=18, 0x0096EE90 EQ=2 NEQ=0 NOADDR=12, 0x0093D140 / 0x0093D180 NEQ=0. vtgate2 GATE2 OK 4/4. Relocation symbols
(logs/relocs.txt; logs/relocdiff.txt HEAD v new): the new spellings are landed selves or the run's own respells; `?IsStopping@CAIStateGroupBase@@IBE_NXZ`
and `??_7?$CIntelligentPointer@$$CBVCThing@@@@6B@` are emitted by HEAD too (unchanged). ppcheck: n/a (no Alloc row).
hdrcheck2: CAIStateGroup_MeleeCombatNearby2.h and NCreatureMode.h CHANGED, default and every pre-existing macro `=same` (only the new
`_REMOVEMOVEMENTBLOCKINGMODES` differs, as it must); includer proof 435 / 435 SAME. (First placement of the Nearby2 block left a blank-line-only
preprocess diff in 2 includers; the block now sits right after the include guard, 0 DIFF.) Both headers are BEH's (CAIStateGroup*.h, NCreatureMode*.h).
TABLE_CHANGES: 3 rewitness -- the made-up `?RegisterCombatant@CCombatManager@@QAEXPAVCThing@@0_N@Z` (w 0x0093E5E0 -> 0x0095B280) and
`?IsAbleToMove@@YI_NPAVCThing@@@Z` / `?RemoveMovementBlockingModes@@YIXPAVCThing@@@Z` (w 0x0096EE90 -> 0x009212C0): the ported binders stop emitting them but
the row-local models of 0x0095B280 / 0x009212C0 still do (grep of rebuild/src/compiled), so the lines stay with a live witness (NAME_FIXES leads) -- and
2 replace (the 0x0093D140 / 0x0093D180 access respells, w 0x0093E5E0). `?IsInCombatMode@CThing@@QAE_NXZ` has no table line (BEH34).
land_check pre (no-claim): PASS with `T3PORT="0093e5e0:nf296 0096ee90:nf296"` -- T3_PORT_QUEUE line 348 (nf296 0x006621A0, unit 4) names both rows in
its text; this run is that port: hand step, close line 348 (T3_PORTED / T3_CLOSED).
EXPECTED_MOVES (trksim2, TABLE_CHANGES applied): 0x0093D140 / 0x0093D180 agree_unverified -> agree_pdb. 0x0085F3E0 / 0x0085F600 / 0x006EDC50 stay
split_fixable while 0x009212C0 / 0x0095B280 emit the made-up forms.
