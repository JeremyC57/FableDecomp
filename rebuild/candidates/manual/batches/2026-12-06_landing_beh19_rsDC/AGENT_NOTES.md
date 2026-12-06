# Agent BEH19 (2026-12-06): behaviour lane after BEH18 (worktree wt_BEH19 = HEAD 619989759f)
Tools: BEH18's tools/ copied (paths -> agentBEH19 / wt_BEH19, claim BEH19). Overlays per run (runs/<run>/HEADERS = HEAD + that run's opt-ins).
Tracker baseline regenerated on this worktree: $A/trk/rec.json (agree_pdb 33,479). Probes (not rows): probe/vtphys.cpp, vtvil.cpp, vtnoise.cpp.

## Runs
| run | rows | status |
|---|---|---|
| rsDC | 0x00835AA0 CThingDeadCreature::CreateFromDef, self QAE -> MAE (PRIORITY beh19) | **READY** (strict MATCH PASS, pk 0 NEQ, land_check no-claim PASS) |
| rsC | 0x004C9030 CThing::CThing, self QAE -> IAE, onto CThing.h; NoThings | **graded, HELD for RULINGS_NEEDED 1-3** (strict RELOCATION_MATCH PASS, GATE2 OK, pk 0 NEQ, land_check no-claim PASS) |

Neither run closes a T3 line. Landing order: rsDC (independent) any time; rsC after the rulings. They touch different headers.

## Item 1: rsC
- 0x004C9030 EQ 237 on engine/CThing.h: FABLE_RETAIL_CTHING + _ORIGINAL_VTABLE + _ORIGINAL_SAVE (BEH14/16 staged, still one add-only block on
  619989759f) + _DTOR + _MANAGERACCESS + _CLASSTYPE_CTOR + **new _NOTHINGS** (public static long NoThings, Ego_d one PDB set), CClass.h _CTOR
  (rsK), the existing CVectorMap.h _CTOR (`Dirty(false)`: the `mov [esi+51h],bl`, which also makes VC pick ebx over edi), CThingManager.h
  (CClassFactory& base), STLP_LIST, and **new stlport/fable_containers.h FABLE_RETAIL_STLP_BITSET_CTOR**: the header's bitset<274> had no
  constructor, so `UsingComponents()` emitted nothing; STLport 4.6's `_Base_bitset() { _M_do_reset(); }` is the 9-word memset retail expands
  at 0x004C904E. Placed in `bitset` (not `_Base_bitset`) so no line above abort() at line 2351 moves (RULINGS 2).
- vtgate2: ??_7CThing 46 slots OK (37 bound, 9 tiny stubs unbound with FableWin names), ??_E bytes EQ 30 -> GATE2 OK. pk: EQ 1 / NEQ 0: the
  TU defines the existing FABLE_RETAIL_STLP_LIST_DTOR_IN_LIST so its gained pick-any ~list<CTCBase*> copy is retail's 62-byte 0x004CC220
  body (without it: a 5-byte jmp, NEQ at a table address = an NF532-4 hold at land_check post). HEAD's dtor 0x004C8310 object carries that
  NEQ copy today (debt; the held dtor could take the same macro when it lands).
- NF532-4 / symeq: both runs flip a self, but each leaf is byte-EQ to retail and no other landed object defines the new self symbol, so
  there is no second copy to compare; symeq not needed.
- NoThings: TABLE_CHANGES add (witness 0x004C9030) + rewitness g_thingCount -> 0x004C8310. The dtor 0x004C8310 cannot join: T3 nf310 holds it
  (land_check holds stage; binders 0x00836A50 / 0x004CD3E0 / 0x00838740 / 0x006A5D50 bind non-PDB ~CThing spellings, each a class-vftable port
  of its own). Its NoThings respell is staged and graded: runs/rsCx/held_dtor (EQ 412, GATE2 OK; pk NEQ 1 = the same ~list, as HEAD).
- Headers outside the named set: stlport/fable_containers.h (HEADER_REQUESTS 1). Checked: not in BRIEF_DEF15.md's set; agentDEF15 has no staged
  copy of it, CThing.h, CClass.h or CVectorMap.h. Nothing in rebuild/ or tools/ defines STLP_BITSET_CTOR / CTHING_NOTHINGS / CTHING_ORIGINAL_SAVE.
- **Binder triage (why the unit is not whole; RULINGS 1).** Probes with the shared headers + vtgate2:
  - 0x005296B0 CThingPhysical ctor (T3 nf374 named): ??_7CThingPhysical (0x01244E84, 60 slots) BAD in 15 slots: 11 overrides CThingPhysical.h
    does not declare (slots 2 Save, 3 SerialiseGameState, 4 ConstructFromLevelScript, 7 CopyGameState, 8 OnCreate, 9 InitialActivate, 11 OnDie,
    19 WorldUpdate, 25 DrawGetEditDrawInfo, 35 DrawGetPhysicsDebugInfo, 36 DrawPreparePrimitivesForRendering) + ~CThingPhysical for the ??_G
    0x005297D0 bytes, and 3 slot selves with non-PDB landed spellings (54 0x005297A0 `?Get@T@@QAE_NXZ` = IsFragile, 58 0x005297F0 PeekPMaterial
    QAE, 59 0x006A68F0 ModifyHealth AAE; NAME_FIXES; self-only, no reloc_bindings lines). Also HealthOverTimeEffects is opaque `unsigned char[4]`
    in the header; the ctor's inline list construction needs it typed (an #ifdef/#else member opt-in, list<CHealthOverTimeHelper>).
  - 0x005299C0 CThingVillage ctor (T3 nf374 line 2775's actual port: bind ??0CThingPhysical@@QAE@K@Z instead of ??0CThing@@QAE@J@Z): needs
    all of the above plus ??_7CThingGameObject (71 slots, 19 BAD: + slots 4/7/8/9/19/37/38/39/41 GameObject overrides, 37 0x005298E0 made-up
    self AssignTarget_005298e0) and ??_7CThingVillage (19 BAD: + slots 8/22/25/27/36/47 Village overrides).
  - 0x008385B0 CThingNoise::Create (T3 nf437 family, 7 rows): ??_7CThingNoise (46 slots) BAD in 4 only (OnCreate 8, WorldUpdate 19,
    DrawPreparePrimitivesForRendering 36, ??_G 0x00838740 bytes), but nf437 closes only with all 7 rows' helpers moved onto CThing.h.
  - 0x00838530 CThingNoise ctor binds a third alias of 0x004C9030, `??0CThing@N_004c9030@@QAE@J@Z` (made-up namespace), not in the brief.
- Next agent: the CThingPhysical cascade first (CThingPhysical.h override opt-in + 3 self respells + the typed list), then 0x005296B0, then
  CThingGameObject / CThingVillage for 0x005299C0 (closes nf374 2775); nf310 (dtor binders) and nf437 separately.

## Item 2: rsDC 0x00835AA0 (PRIORITY beh19) -- READY
- New add-only FABLE_RETAIL_CTHINGDEADCREATURE_CREATEFROMDEF (engine/CThingDeadCreature.h, protected virtual override); body
  `KillLocked = def.StartKillLocked;` on CThing.h ORIGINAL_VTABLE + CThingBaseDef.h. EQ 32, strict MATCH PASS, pk 0/0/0, no ??_7 emitted,
  trksim agree_unverified -> agree_pdb. Closes BEH18 NAME_FIXES line 3.

## Checks
- Every new object: strict headers + strict leaf, 0 WARN; relocation check by vland (RELOCATION_MATCH / MATCH). ppcheck not run (no new Alloc
  row; both runs are ports of landed rows, BEH15/BEH18 precedent). hdrcheck2 per run in runs/*/logs; header diffs are pure additions inside new
  `#ifdef`s nothing defines (includer proof by that rule; all moved asserts were already FABLE_STATIC_ASSERT_AT).
- land_check pre: claim-only FAIL; the no-claim copy PASSes for both runs (runs/*/logs).

## Not reached (context)
- Item 3 (0x00970610 / 0x0095B280, MinionSitAtWork 0x0090F770 / 0x0090FBF0, 0x00934920, CThingMarker, JackOfBladesStage3, BackAway /
  HeroTitle / Marriage, nested entity-script Allocs): not started.
