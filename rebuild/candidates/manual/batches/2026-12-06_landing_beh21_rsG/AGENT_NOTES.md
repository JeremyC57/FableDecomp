# Agent BEH21 (2026-12-06): behaviour lane after BEH20 (worktree wt_BEH21 = HEAD d396ea8614)
Tools: BEH20's tools/ copied (paths -> agentBEH21 / wt_BEH21, claim BEH21). Changes: newpay.py keeps a re-landed row's registered PassPattern
(asserts the test prints it; rsPA's 0x005297A0 hold) and applies relabel.tsv's module as well as its name; land_check_port.py / lcport.sh = the
no-claim copy that also skips the T3 lines named in $T3PORT (the run's own port lines), so stale + HEAD grade run for a port run; mkres.py says
"strict headers" (gradeRunNew grades SH=1). trk/rec.json = naming_status on HEAD; EXPECTED_MOVES measured with relabel_tab.py applied to shadow
copies of build_candidates.ps1 / functions.tsv / auto-re-candidates.tsv (EXTRA_REPS) and each run's TABLE_CHANGES (apply_table writes nothing
when any line misses: a "dup add" for a (symbol, target) pair already in the table must be left out).

## Landing order
1. **rsG** (READY; T3 nf305's port, line 916): 0x00838A40 CThingGameObject::OnCreate self QAE -> MAE + all its binders 0x0083B610 / 0x0083BA20 /
   0x0083BE20 / 0x0083D6F0 (self respells too). 5 RELOCATION_MATCH PASS.
2. **rsV** (READY after rsG; T3 nf374's port): 0x005299C0 CThingVillage ctor on the headers (binds ??0CThingPhysical@@QAE@K@Z at 0x005296B0),
   thin ??_GCThingGameObject 0x005298C0, 0x005298E0 SetThingStandingOn (relabel), 0x00529A20 ModifyHealth, 0x004C73B0 CThing::operator delete
   (relabel; so the thin row's new binding equals the self). 4 RELOCATION_MATCH + 1 MATCH PASS.
   Landing takes each run's runs/<run>/HEADERS, NOT $A/HEADERS (that cumulative overlay still carries rsC's `_NOTHINGS` / fable_containers.h).
3. held_rsVd (RULINGS_NEEDED 1): ~CThingVillage 0x0083B390 + thin ??_GCThingVillage 0x00529A40 (graded MATCH; held on the dtor TU's ??_G copy).
4. Then (not done here) one unit: rsC (BEH19) + rsPC (BEH20) + the CThingNoise ctor / Create (below). rsV releases rsPC's T3 nf374 hold, but
   ruling 1 (BEH20 landing) still ties rsPC to rsC. rsPC's EXPECTED_MOVES `004c73b0 split_unknown split_fixable` goes stale once rsV lands;
   its TABLE_CHANGES (2 replaces) still apply after rsG + rsV (apply_table on a copy: 0 misses).

## Checks (every row of rsG / rsV)
strict headers + strict leaf vland grade (no RELOC_IDENTITY; the only WARNs are naming notices on the thin row); pk_all 0 NEQ in every object;
vtgate2 GATE2 OK on every object (VTG_EXTRA = rsG + rsV SELF_SYMBOLS); hdrcheck2 every pre-existing macro =same; includer proof (union of both
runs' headers) 5,032 includers, 5,031 SAME + 1 __FILE__-path DIFF; NF532-4 identity: no new self symbol is bound at another address or is another
landed row's // Leaf: (only ?OnCreate@CThingGameObject@@MAE_NXZ was bound already, at 0x00838A40 itself), so symeq not needed; no landed row
#includes a re-landed source; trksim EXPECTED_MOVES with relabel + TABLE_CHANGES; land_check pre run (claim-only FAIL; rsV no-claim PASS; rsG
no-claim stops only on its own T3 nf305 line, the port copy PASS). ppcheck not run: no Alloc row (ports only; BEH15/18/19/20 precedent).
Tests: re-landed rows print their registered PassPattern (newpay asserts it): new tests for 0x005298C0 (VECDELDTOR_OK), 0x00529A20
(PASS_00529a20), 0x004C73B0 (HEAD test, made-up function name -> the class member) and 0x0083BA20 (HEAD test, draw-extent names -> MaxHealth /
Health); the others keep their HEAD tests.

## Item 1 (PRIORITY beh21, 0x005299C0)
- 0x005299C0 on the headers was EQ 79 first try once CThingVillage's CurrentGraphic is the Ego_r CEngineGraphic with
  FABLE_RETAIL_CENGINEGRAPHIC_CTOR (FableWin ??0CEngineGraphic@@QAE@XZ). BEH20's "+0x24 PThingStandingOn DIFF" was not the GameObject ctor:
  +0x24 = 0x005299E4 `xor eax,eax`, the start of the CurrentGraphic zero stores its probe (opaque `unsigned char CurrentGraphic[14]`) lacked.
- New add-only opt-ins (nothing defines them; hdrcheck2 every pre-existing macro =same; includer proof 5,032 includers, 5,031 SAME + 1
  __FILE__-path-only DIFF, CTCEnemy_IsEnemyOf_0076cce0.cpp):
  - CThingGameObject.h `FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES` (needs ORIGINAL_VTABLE): virtual ~CThingGameObject + slots 4 ConstructFromLevelScript,
    7 CopyGameState, 19 WorldUpdate, 37 SetThingStandingOn, 38 / 39 GetThingStandingOn, 41 OnCollision (public), 8 OnCreate, 9 InitialActivate
    (protected); the ones an older opt-in declares sit under #ifndef of it (LEVELSCRIPT, VSLOTS2, WORLDUPDATE, STANDINGON, ONCOLLISION, ONCREATE,
    AI_RELATIONSHIPS_PASS29).
  - CThingVillage.h `_OVERRIDES`: virtual ~CThingVillage + slots 25 / 27 / 59 / 22 / 47 / 48 / 36 (public), 8 OnCreate (protected), GetCurrentGraphic
    IBE when DEFINITION is off; `_CURRENTGRAPHIC` (an `#elif` beside DEFINITION's member: same type CEngineGraphic, offset, size).
  - CThingSwitch.h / CThingPhysicalSwitch.h / CThingHolySite.h `_ONCREATE` (UAE / MAE / MAE per both PDBs). CThingHolySite.h's bare
    FABLE_STATIC_ASSERT (line 45) pinned as FABLE_STATIC_ASSERT_AT(45, ...).
  - CThing.h: BEH20's `_OPERATORDELETE` only (rsV's ??_G rows need it).
- Header set: all CThing family (BEH). Not in BRIEF_DEF17.md's set; agentDEF17 stages only stlport/fable_containers.h, which I did not touch
  (no diff to hand back).
- vtgate2 on the ctor object after the opt-ins: only slots 37 (0x005298E0), Village 8 (0x0083B610), Village 59 (0x00529A20) were BAD; with rsG +
  rsV SELF_SYMBOLS as VTG_EXTRA every object is GATE2 OK. Slot 8 (0x00838A40) and 19 (0x00838BA0) already had the PDB spelling bound by a
  binder (0x00835FD0 MAE, 0x006666A0 UAE), so the gate did not need them; 0x00838A40 was still done (rsG) because 0x0083B610's port moves its
  binding off the self (the rsPC objection).
- Not done from the brief's list: **0x00838BA0 CThingGameObject::WorldUpdate** + binders 0x0083B9E0 / 0x0083D060 / 0x0083D700 (made-up byte
  GetState; their selves are byte-returning WorldUpdate stand-ins: `call ; dec al ; neg al ; sbb al,al ; inc al` = `== 1`). Not needed by the
  gate (UAE already bound by 0x006666A0). **NOT DONE (context).** Its self row (`CThingCreatureBase::EditWorldUpdate` local model) calls
  0x006A6880 (whose landed leaf is already ?WorldUpdate@CThingPhysical@@UAE_NXZ; only this binder's ?Helper1@CThingCreatureBase@@QAE_NXZ is
  wrong, so porting the group also closes that item-4 address) and 0x00838AA0 (T3 nf386: ?UpdateStandingOnThing@CThingGameObject@@IAEXXZ,
  protected, both PDBs). Next run: prove the three `== 1` binders on their headers first (WorldUpdate overrides, PDB spellings per class),
  then the self on CThingGameObject.h (_OVERRIDES already declares WorldUpdate) + an UpdateStandingOnThing declaration; nf315 / nf386's port.

## Item 2 (CThingNoise, T3 nf437) -- triage only
- nf437's seven rows: 0x008385B0 CThingNoise::Create, 0x0089B780, 0x0089BB30 (CGameScriptInterface), 0x0093B8B0, 0x009547D0, 0x00954B50,
  0x00954E30 (CAIStateGroup): all seven still define row-written FABLE_FORCEINLINE helpers (GetComponents / FindTC / FindTCPick; none
  includes engine/CThing.h). None closes yet; the line closes when the helpers move onto engine/CThing.h for all seven.
- 0x00838530 ctor (`push 0Eh ; call 004C9030 ; vptr 0x01272EE4`) on CThingNoise.h `_CTOR` + CThing.h `_CLASSTYPE_CTOR` would bind
  ??0CThing@@IAE@K@Z while 0x004C9030's self is QAE: it lands with rsC (as rsPC). Its object emits ??_7CThingNoise (BEH19/20: BAD 8 / 19 / 36
  + ??_G 0x00838740 calling ~CThing through a non-PDB spelling, nf310's dtor unit). So: rsC + rsPC + 0x00838530 + 0x008385B0 (+ the
  CThingNoise overrides, + nf310's ~CThing spelling) is one unit for the next agent.

## Item 3 (rsC + rsPC): not started (needs item 2's unit). Item 4: 0x006A4D20's binder moved onto its MAE self (rsG); 0x004C73B0 self
respelt ??3CThing@@KIXPAX@Z (rsV; 8 binders still made-up); 0x006A6880 closes with the 0x00838BA0 group; 0x006A4CF0, 0x006A5AF0 untouched.
held_rsVd's question: R-LINKORDER-1 (owner delegated, 0x009F3DA0 landed with its discarded ??_G copy) may already cover it.
