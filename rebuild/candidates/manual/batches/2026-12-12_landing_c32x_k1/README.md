# Landing c32x_k1 (2026-12-12): in-place run k1 of landing group C32XS

Agent C32X (Codex pass 32 regate), coordinator account A, landing group C32XS (land_cw.sh: session_kit/run_template.sh, land_check
pre / land / post). Agent README: AGENT_README.md.

## Rows (in place)

| address | new leaf | HEAD strict | new strict | new plain | test |
|---|---|---|---|---|---|
| 0x0049D000 | `??0CEnginePrimitiveWeatherMask@@QAE@ABVC3DBoundingSphere@@ABVC3DBoundingBox@@ABVCMatrix...` | HEADER_POLICY | MATCH | MATCH | PASS |
| 0x004AD700 | `??$GetAllLeafThings@VCThingBuilding@@V?$vector@PAVCThingBuilding@@V?$allocator@PAVCThin...` | HEADER_POLICY | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x006A4F60 | `?GetNavCollisionLineList@CThingPhysical@@QBEXAAV?$vector@VC2DLineF@@V?$allocator@VC2DLi...` | HEADER_POLICY | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x00744830 | `?IsPlayerLineOfSight@CTCPerceiveThing@@QBE_NXZ` | HEADER_POLICY | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x00744870 | `?IsPlayerExtendedLineOfSight@CTCPerceiveThing@@QBE_NXZ` | HEADER_POLICY | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x00939ED0 | `?IsRunnable@CAIStateGroup_MinionGuardReactToPlayerWithWeapon@@UAE_NXZ` | HEADER_POLICY | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x00947810 | `??$?0VCThingBuilding@@@?$CIntelligentPointer@$$CBVCThingBuilding@@@@QAE@AAV?$CIntellige...` | HEADER_POLICY | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x00947840 | `?IsMealTime@CAIStateGroup_StayNearFoodHall@@ABE_NXZ` | HEADER_POLICY | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x00947A30 | `?Update@CAIStateGroup_StayNearFoodHall@@UAEXXZ` | HEADER_POLICY | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x009F7050 | `?GetInfo@CVsyncCallbackTimer@@QAE?AUCVsyncCallbackTimerInfo@@XZ` | RELOCATION_MATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x009F70E0 | `??0CVsyncCallbackTimer@@QAE@XZ` | HEADER_POLICY | HEADER_POLICY | RELOCATION_MATCH | PASS |
| 0x00A73D70 | `?GetNavigationLines@CPhysicsMesh@@QBEABV?$CArray@VC2DLineF@@@@J@Z` | HEADER_POLICY | MATCH | MATCH | PASS |
| 0x00CBEB1A | `?InitializeMusicTypes@@YIXXZ` | HEADER_POLICY | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x00CBFB7D | `?RunCutsceneMacro@@YIXABVCCharString@@AAV?$map@VCCharString@@VCScriptGameResourceObject...` | RELOCATION_MATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |

## Notes
- Part of slice S1A (k1 + k2 in place, then k1n's four new Codex rows 0x0072FB70 / 0x0091B570 / 0x009F73C0 / 0x00CBF7FE, which need the
  k1 / k2 respells): PDB respells of callees and globals the Codex rows bind (CVsyncCallbackTimer statics, Ego_d; AtmosMusicType,
  GlobalCutsceneOverridingMusic, RenderingEnabled, Ego_d PUB32; 0x00744830 IsPlayerLineOfSight; 0x00947840 IsMealTime; 0x00A12D20 callee
  GetNavigationLineList). Three rows (0x006A4F60, 0x00A73D70, 0x00CBEB1A) moved onto the shared headers and now pass strict.
- 0x00947840 + 0x00947A30 both emit IsMealTime under its PDB name: 0x00947840 now defines it `inline` and instantiates it through an
  anonymous-namespace explicit instantiation (GOTCHAS nf88 form), so both copies are pick-any and identical (83 B, cce0ab5a943d); a real
  VC7.1 link of all 31 S1A objects has no LNK2005 (evidence/ and the s1a group files in AGENT_README).
- 0x00AEB990 was dropped from k1 after the first landing attempt (group C32XR, reverted): its same-TU FindVisible stand-in (103 B) would carry
  0x00AEB2D0's PDB name, a strong NEQ copy (R524-1). Declaring it only changes the row's bytes (register allocation). It stays as at HEAD;
  its three NAME_FIXES (0x00AEB550 / 0x00AEE560 / 0x00AEB2D0) wait for a 0x00AEB990 rework.
- T3_PORT_QUEUE: closed, settled by this slice (T3_CLOSED.tsv): flatten2 0x008FCF60 / 0x00744830 / 0x00744870 (the shared made-up names
  become their own PDB members) and nf391 / nf396 0x006CE220 (Codex's 0x006CDDF0 RESOLVED.tsv binds its call sites to `~vector`, so the
  row is the vector member). Pulled for the land and restored byte-identical (R47-2 / R58-2; T3_ASIDE_RESTORED.json): nf311 / nf326
  0x00CBFB7D (they ask for a later port; this run only respells two globals). g_pScriptRunner (0x013D2838, landed PActiveProcess) is not bound.
- 0x009F70E0 strict stays HEADER_POLICY as at HEAD (the shared header's std::list ctor is not inlined); landed with ALLOW_HEAD_POLICY.

## Coordinator's checks (land_check reports)
- screen ($L/k1): no oracle.tsv, no binaries, no file over 400 KB, no hex dumps
- holds: claim C32XS done; no T3 line, live lock or open claim names any of the 14 rows
- results: RESULTS.tsv has one header and one line per row (14)
- stale: orig/ equals HEAD (28 files); head/payload.json equals a fresh payload for all 14 rows
- stale: HEAD graded into headwd/ and pk_all run on all 14 HEAD objects (pk_head_<addr>.tsv)
- lander: 14 landed, 0 held; multi-target lines 20 -> 20
- pk_all --leaf on all 14 landed objects: each `# leaf` line names the row's self; 0 leaf-referenced NEQ outside RN564-2; 63 NEQ debt line(s), each also NEQ in HEAD's object (listed in UNEXPECTED.txt)
- re-witness (slot reader, 14 rows): rows with a missing pair 0 of 14; control 11 of 11 table lines reproduced (0 through a slot), 0 not
(group) tracker against base.json: exactly the 29 expected moves; agree_pdb 34502, agree_std 5680

## Debt
- R-HOSTMODEL: HEAD's model-only tests kept unchanged (DEBT.tsv, one line per row that has one).
- pk_all: 63 NEQ debt lines, all in 0x00CBFB7D's object and each also NEQ in HEAD's object (UNEXPECTED in logs).

