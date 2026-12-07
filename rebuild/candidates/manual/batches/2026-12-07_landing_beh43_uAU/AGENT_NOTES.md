# Agent BEH43 (2026-12-07): behaviour lane after BEH42 (worktree wt_BEH43)

Tools: BEH42's tools/ copied and repointed (agentBEH43 / wt_BEH43 / claim tag BEH43); new: tools/pc1.sh (clang pre-check with the VC7.1 system
include dir for rows and tests). git: none run (naming_status under the `nogit` shim; lcnc.sh drops it for land_check). Every grade / compile /
land_check waited on $S/LANDING_IN_PROGRESS (never present during this session). No background job left; every lvw* dir deleted; the probe run
(uMSh) deleted. The container was replaced once mid-session (an `evid` / `trksim2` call was killed with 137); both were re-run, nothing lost.
Headers (each run's HEADERS/ is authoritative; none in BRIEF_DEF36.md's set): engine/CTCCreatureModeManager.h (BEH set) NEW opt-in
`FABLE_RETAIL_CMODEBASE_INLINE_DTOR` (uMS2); engine/CCreatureAction_BalverineCorneredJumpIntoSky.h and engine/CCreatureAction_BalverineBreakOffFromCombatLong.h
`_CTOR` opt-ins + pinned asserts (uBV; generated class headers with earlier opt-ins, the uBL LungeAttack form). uAU / uAF change no header.

## Landing order (disjoint rows; each run grades on HEAD alone)
1. **runs/uAU** (ACCEPT x1, READY; land_check pre PASS) -- CModeBase vftable slot 2: 0x00739E40 `?AnimUpdate@CModeBase@CTCCreatureModeManager@@UAEXAAVCAnimateThing@@@Z`
   (FableWin only: one PDB, used as proven). agree_unverified -> agree_pdb.
2. **runs/uAF** (ACCEPT x2, READY; PASS) -- CAnimFilterOfGroup slots 0 / 1: 0x0073E940 `??R...` (relabel.tsv `operator()`, DESCRIPTIVE_REMOVE.tsv for its
   descriptive line) and 0x0073E9A0 `?Clone@...@@UBEPAVCAnimFilterBase@@XZ`. agree_descriptive / rtti_identified -> agree_pdb.
3. **runs/uMS2** (ACCEPT x2, READY after 1 + 2; PASS) -- ruling 5's 0x008CC310 ??_G / 0x008CC330 ??1. TABLE_CHANGES 1 delete; relabel 0x008CC310;
   NEW CTCCreatureModeManager.h opt-in. vtgate2 (VTG_EXTRA uAU + uAF): only ??_7CAnimFilterBase slot 2 BAD (/Os copy; ruling 4's debt).
   agree_unverified / split_fixable -> agree_pdb. Two RULINGS_NEEDED (recipe for ??1, the inline-dtor opt-in) and one confirmation (ruling 4 coverage).
4. **runs/uBV** (ACCEPT x4, READY; PASS) -- scope 2: the two Balverine pointer-form ctors and both AI-state Updates; TABLE_CHANGES 6 deletes (all three
   pointer-form ctor lines incl. 0x008CCC70's, the made-up CCorneredMethods / CJumpAtFleeingMethods members). Five moves to agree_pdb.
No HAND_TABLE_CHANGES, no derived `??_E` slot line, no DESCRIPTIVE_NAMES add, no R522-7 in-place rename (all ports), no T3 line names a run row (no
T3_PULL), no pool batch.

## Gates (9 rows)
Strict headers + strict leaf 9/9 (MATCH 1, RELOCATION_MATCH 8, test PASS); relocation-symbol check (each run's logs/relocs.txt); pk_all NEQ=0 on all
9; vtgate2 GATE2 OK uAU 1/1, uAF 2/2, uBV 4/4; uMS2 as above; hdrcheck2 default and every pre-existing macro `=same` (uMS2, uBV); includer proofs
394/394 (uMS2) and 10/10 (uBV) SAME; wsweep nothing missing; trksim2 moves as listed; land_check pre (no-claim) PASS x4; ppcheck n/a (no Alloc row).

## Recipe notes
- **Base-slot BADs of the uMS ??_G helper were mostly not names.** Of BEH42's held footprint: CModeStandBase slots 5 / 6 were the missing
  `FABLE_RETAIL_CMODESTANDBASE_ACTIVATE` / `_DEACTIVATE` declarations (0x008621A0 / 0x00861D00 were already PDB); the pk NEQ x4 on
  `??0?$CIntelligentPointer@VCThing@@@@QAE@ABV0@@Z` was the implicit member-wise copy (`FABLE_RETAIL_CINTELLIGENTPOINTER_COPY` gives retail's GetPItem /
  SetPItem copy, EQ); the CBaseIntelligentPointer vtable disappears with it; the CModeBase ??_G copy needed ~CModeBase inline (retail inlines it in
  0x00739EE0); only CModeBase slot 2 and CAnimFilterOfGroup slots 0 / 1 were made-up selves (uAU / uAF).
- **??1 rows: call the implicit destructor qualified** (`p->NS::C::~C()`) instead of the copy helper: the object emits the ??1 COMDAT with exactly its
  callees; no base vtables. A ??_G row still needs the copy helper (only a vptr store emits the vtable).
- **The retail CAnimFilterBase ??_G (0x0041CCE4) is a /Os copy** (`pop ecx`); every /O2 TU that emits ??_7CAnimFilterBase reads NOTE/BAD there.
- **CAnimFilterOfGroup::operator()** returns bool and still compiles to `sub ; neg ; sbb ; inc` (HEAD's "needs a long" comment was wrong).
  CDefString::GetCRC inline sits under CDEFSTRING_TRANSFER + CDEFINITIONMANAGER_LOADBINARY_PASS29 (no other effect without CDefinitionManager.h).
- **AI-state Update on headers** (uBK form): `EAIActionReturn result = AIAction_CombatPerformActionAndWait(CX(GetCreature(), *PTarget), false);` as
  its own statement (inside the if-condition the temporary needs an EH state flag); `(long)(CWorld::GetFrame() + fps * 5.0f)` with fps read first;
  keep HEAD's nested `if (result == FINISHED) { Terminate(); return; }` -- the flattened form moves the ebx save (2-byte DIFFER).
- `CThing::GetTC<CTCVolumeContainmentTracker>` (HasTC bit + Components lookup) on the header reproduces 0x0094F640's unchecked tracker local exactly.
- 0x008CCD70 does not call the LungeAttack ctor: its `N_008ccc10` binder is a made-up spelling of the DropInFromSky ctor 0x008CCC10 (NAME_FIXES).

## Not done / held (HELD.tsv)
0x008CCD70; the CCombatSequence OnCreate pass (20 rows); 0x009624D0, 0x0096FCD0 / 0x0096FF10; the public FinishAction@CCombatActionBase callers;
SetKiller + OnDie; the pool (57). All for context.
