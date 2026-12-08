# 006aa720 CThingPlayerCreature::SetPlayerCreatureActionForMelee -- B12A run 3 (2026-12-08)
Lessons:
- hand732 (2026-11-03): only residue = the GetProximityForNavigation argument (by-value inline getter -> dead return-value $T);
  direct member read was RELOCATION_MATCH (p13x, throwaway public mirror).
- Owner decision 2026-11-22 (AUTH18 0x0093D270 TERMINAL): land the `const float&` form as Inferred, opt-in
  FABLE_RETAIL_CCOMBATMANAGER_PROXIMITY_REF_INFERRED (engine/CCombatManager.h); the decision names this row's call site 0x006AAA24.
  Landed precedent 0x0093D270 (rebuild/src/compiled/00/93/...IsRunnable_0093d270.cpp) carries an `// Inferred:` line.
- The 2026-11-03 draft once hung cl.exe (ADVISOR_DECISIONS_B 2026-11-22): watch the watchdog.

## Result (B12A run 3, 2026-12-08): RELOCATION_MATCH, 9 grades (count_grades.py)
- Source: 006aa720.cpp (= v/r13.cpp; differ/006aa720.cpp updated to it). payload.json + oracle.tsv by addmatch.py; strict vland
  (FABLE_HDR_OVERLAY=hdr, LANDVERIFY_STRICT_HEADERS=1): RELOCATION_MATCH / behaviour PASS (vland.log). name_gate.py: NAME_GATE PASS
  with LOCAL_OK.tsv (CCreatureAbilityDef, quarantined; landed 0x0045933D shape).
- What made it match:
  1. FableWin 0x01DEED50 statement order for the kickable block (`bool ignore_navigation = false;` then the NULL_DEF kickable
     pointer, then the navigation TC) -- fixed the init order (r5).
  2. GetSubDef<CKickableDef> body visible in the TU but out of line (engine/CDefClassBase_GetSubDef.h with
     FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE, + CDEFINITIONMANAGER / CRESOURCELIST so the body compiles; landed precedent
     0x0066BC10). c2 then sees the out pointer is not retained and keeps the def in a register, giving retail's fused
     `dec [ecx+4]; jne` release instead of the count-ref shape (r12: DIFFER(1224v1212) -> RELOCATION_MATCH).
  3. Inferred FABLE_RETAIL_CCOMBATMANAGER_PROXIMITY_REF_INFERRED (owner decision 2026-11-22 names 0x006AAA24; precedent 0x0093D270).
- Pick-any: pickany_vs_retail.py all EQ; pk_all.py 9 EQ, 2 EQ_AMBIG, 71 NOADDR, 0 NEQ (pk_all.txt).
- Test 006aa720_test.cpp: links r13.obj; 21 scenarios. Action constructors are extern "C" __fastcall stand-ins mapped by
  /alternatename (landed test 0x008C3CE0 pattern), so the test defines no class that has a shared header. Controls: mutant
  m1 (`GetType() == 12`) FAIL ("stab type 13: action kind 2 (want 1)"), mutant m2 (RemoveThingFromPrimarySlot(true)) FAIL, empty
  object LINK_FAIL (mut/).
- Header opt-ins (hdr/README.md): three _CTOR(S) declarations inside the action classes' _VIRTUAL_MODEL bodies
  (0x0087FDF0, 0x0087FD20, 0x0087CDF0 / 0x0087CEC0). No NAME_FIXES.
