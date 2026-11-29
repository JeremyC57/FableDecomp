# NF493 notes (2026-11-29): NF492's proven name fixes

## Setup
- NF491's tools copied to tools/ with `agentNF491` -> `agentNF493` and lock owner NF491 -> NF493 (README.txt kept as it was).
  setup489.sh no longer copies NF489's symbol cache: work/symcache starts empty (caches were reset after the Codex header landing).
- New tools: tools/facts493.py (per-address catalog / self / table facts, read-only), tools/edit493.py (exact-string hand edits on the
  landed sources, one `// Naming (NF493 ...)` line appended per row; work/spec_<b>.py holds every edit).
- Batches run through NF491's chain: mkb491 -> test precheck -> lockpre491 (lock, then precheck HEAD + new) -> chain491 (runpair489 vland
  HEAD / new, strictpair485 = r449d, gate489 objgate, gchain489 = post census ref_scan491 + namegate489 + pk / link / xrcheck + xr2 + linkv,
  newname491) -> finalize491 -> tchg491 -> censusv491.

## The 37 NAME_FIXES lines: where each went
State rebuilt from self_symbols.tsv, the rows' `// Leaf:` lines and reloc_bindings.tsv, not from the stale wrong_spellings column
(006b74b0's self is already QBEJXZ; 007ea290 / 00b50c60 carry stand-in Leafs). STATUS.tsv has one line per address reached
(NAME_FIXES addresses + the 19 losers + unit callers): 15 ACCEPT (b1 9, b2 3, b3 2, b4 1), 22 held, 4 already right, 2 owner items.
Census of all old / new spellings before batching: work/rs_pre1, work/rs_pre2 (no locks; 73 + 145 rows compiled, fresh cache).

## Batch b1 (9 ACCEPT / 6 units, 009d5410 held after the definer link): in-place flips and proven loser renames
- Units: 009d5410 (FreeBuffer AAE); 00a61f40 (Set MAE: the unused +0 `__vftable` field became the vfptr, State stays +0x04); 00697080
  (GetControlAngleXY UBE, slot 7; the slot-1 stand-in virtual takes const as its PDB slot GetRenderCamera(float) const, a virtual call:
  no symbol); 009ea640 + 009ea620 (CopyBack AAE; the loser 009ea620 -> CopyFrontBufferToBackBuffer AAE, field names swapped to the copy
  direction); 00a668e0 + 00a66ed0 + caller 00ab6240 (CKeyboard IAE; loser 00a66ed0 -> CMouse IAE, local model renamed CKeyboard -> CMouse,
  R487-1; caller respelled through its existing bodiless CKeyboard declaration, NF443 form); 00997e90 (-> ParserReadPastSeparator CI);
  00a67460 (ReleaseVolume(int) -> Uninitialise(bool), R489-3).
- Gates: vland HEAD = new (RELOCATION_MATCH 6 / MATCH 4, tests PASS, tests unchanged: all are standalone models); objgate ALL_EQ 10
  (`.drectve` equal); strict HEADER_POLICY -> HEADER_POLICY 9, PASS -> PASS 1 (00a67460); name_gate NO_WORSE 10 (9 drop the self FAIL;
  00a66ed0 swaps a SHARED_HEADER_AVAILABLE CKeyboard line for the same line on CMouse); pk OK; /FORCE link PASS (duplicates 2 -> 0, new
  unresolved 0, 9 / 9 new names defined); xrcheck: the caller line OK (00ab6240 -> 00a668e0), the self lines are checked as graded self ==
  new self by finalize491; post census of the 8 old spellings NONE outside the units (evidence/census_verdict.txt).
- New-name census: one CONFLICT, 009d5410's new spelling is DEFINED by 009d5bf0 (CBankFileAsync::HandleFailedAllocation) as an inline
  pick-any COMDAT copy from engine/CBankFileAsyncData.h. R491-6: the copy is BYTES_EQUAL to retail 0x009D5410 (47 bytes, the same callee
  relocation; evidence/r491_6_pk_009d5bf0.txt). The chain's link had no definers ("10 rows + 0 definers"), so it never saw that copy;
  rerun with 009d5bf0's HEAD object as definer (work/g/009d5bf0_D, from the census compile; evidence/linkgate.txt, first run kept in
  work/linkgate_b1_first.txt): duplicates HEAD 2 -> new 1, the new one is LNK4006 FreeBuffer (009d5410 v 009d5bf0). R491-6 lands an EQ
  copy only with no new duplicate, so 009d5410 was moved to b1_hold (lock released). The other 9 rows' duplicates are gone (the two
  shared old self spellings).
- TABLE_CHANGES: 1 hand line (replace ?AddMaintainedEventsToEventStore@CKeyboardDX@@QAEXXZ -> CKeyboard IAE, target 00a668e0, witness
  00ab6240); tchg491 found no self-spelling line (callers already bind the PDB names).
- vland prints non-blocking STANDIN_LEAF warnings for the renamed losers (the catalog label is still the old name): CATALOG.tsv relabels.
- 00ab6240 is named in a T3_PORT_QUEUE reason text (nf374, address 0x00A66880, "base-class model needed" for UpdateMaintainedEvents),
  not in its address or unit column; the row already carries the bodiless CKeyboard model that line asked for. Flagged for the coordinator.

## Batch b2 (3 ACCEPT / 1 unit): pilot, member `__fastcall(void* edx)` -> thiscall (shape b)
- 007e3010 HasCameraPhysicsMeshObject_2 QAI (unsigned char) -> HasCameraPhysicsMeshObject QBE (bool); loser 007df3d0 -> its own proven
  name CTCWallMountEffects::HasEffect QBE (local model renamed, R487-1); caller 007efe70 respelled from ?IsUsable@CTCWallMountEffects@@QAE_NXZ
  (no PDB set) to HasEffect.
- First run: 007e3010 DIFFER(16v12). The `return p != 0;` spelling of a bool return emits xor / setne cl / mov al,cl at /O2; four variants
  compiled by hand (work/var, VC7.1 /O2): `return field_c->field_28 ? true : false;` gives the HEAD bytes exactly. Rerun: vland MATCH
  (HEAD = new for all 3), objgate ALL_EQ 3, strict HP -> HP 3, name_gate NO_WORSE (4 -> 3, 4 -> 3, 16 -> 16), pk OK, link PASS (2 / 2 new
  names), census of the 3 old spellings NONE, new names clean (UND 008771a0 only).
- So the shape works when the edx slot is unused; the return spelling may need the conditional form (objgate decides).
- My own slip: finalize491 first held 007efe70 on xrcheck because mkb491 writes the unit (007e3010) as the caller's rename target; the
  callee is 0x007DF3D0. renames.tsv was corrected (target 007df3d0), the deleted b2_hold copy rebuilt (orig/ from the repo by catalog,
  rows re-locked and re-prechecked), xrcheck rerun: OK -> 007df3d0, then finalize: ACCEPT 3.
- TABLE_CHANGES: 1 hand line (replace ?IsUsable@CTCWallMountEffects@@QAE_NXZ -> HasEffect QBE, target 007df3d0, witness 007efe70).

## Batch b3 (2 ACCEPT, 2 held): losers with best-guess names, and one shape (c) pilot
- ACCEPT 00aacfb0: ?UpdateFogColour@CShaderRenderManager@@QAEXXZ (0x009897C0's name) -> ?Commit@CSoundReceiverLH@@QAEXXZ (the table's
  caller binding from 0x00AAD060; class from the RTTI vftable ??_7CSoundReceiverLH@@6B@). Strict HP -> PASS, objgate ALL_EQ, NO_WORSE.
- ACCEPT 00c44860 (libpk): ?SetHeadTurnState@CTCLook@@QAEXJ@Z (0x007517B0's name) -> ?SetDirect@C2DAudioObject@@QAEXJ@Z (caller binding
  from 0x00C4EA30; class of the next libpk rows 0x00C448D0 / 0x00C449C0). Strict HP -> PASS, objgate ALL_EQ, NO_WORSE.
- Both are best-guess names: DESCRIPTIVE.tsv (basis one-source:caller-binding). Each is its own unit (a loser rename alone stops the
  wrong spelling; its owner's flip is what needs the loser in the same batch, not the reverse).
- HOLD 009897c0 (shape c pilot): stand-in view class -> CShaderRenderManager: strict PASS -> HEADER_POLICY (r449d): a header port
  (HEADER_EDITS.tsv); its test also links the old spelling (LINK_FAIL). The shape (c) pilot answer: renaming a non-header stand-in class
  to a header class trips r449d.
- HOLD 00c1ea80 (libpk loser of CMap::GetMemoryFootprint -> CSoundSample::GetSize): renaming the local class remangles its two stand-in
  callees (?BaseFootprintA/B@CMap@@QAEJXZ -> @CSoundSample): objgate NOT_EQ (UND delta), name_gate 5 -> 7 WORSE (R480-5).

## Batch b4 (1 ACCEPT): 008f5ee0 -> ?GetMemoryFootprint@CHeightMap@@ABEJXZ (private const; local model CGameMap -> CHeightMap, R487-1).
- vland MATCH both, objgate ALL_EQ, strict HP -> HP, name_gate 3 -> 2, pk OK, link PASS, census NONE / new name clean. Its caller 0x0081E7B0
  binds the stand-in ?GetMemoryFootprint@CGameMapGrid@@QAEJXZ (not the old self spelling: R489-1, table line untouched).

## Holds found so far
- 00a67420 (ReleaseVolume IAE): its census caller 0x00A67770 (an inline COMDAT copy of ReleaseVolume) is in T3_PORT_QUEUE.tsv (nf296,
  address column), so the unit cannot land. The edit is ready in ready_held/rows/ (00a67420 + 00a67770).
- 004167cd (GetCurrentFrameFinishTimeApproximation IBE): the const self calls the stand-in callee 0x00416219
  ?GetHelperTimeValue@CMainGameComponent@@QAENXZ, which has no proven name (R491-2: hold). Research item.
- 0049e350 (DrawGetEnvironment UBE): its slot is in ??_7CWorld@@6BCIDrawWorld@@@ (CIDrawWorld is at +4 in CWorld, rtti_bases.tsv): an
  override in a secondary vftable, which a single-vfptr local model cannot state (R488-5's hold reason). Ruling needed.
- 005826fa (IsQuitMenuReceivingInput QBE): the correct symbol is exactly 0x005836D2's current self, and 0x005836D2's own name is LEAN
  (IsLoadMenuReceivingInput, not to be landed): landing 005826fa alone makes a duplicate definer. Hold both; ruling needed.
- LEAN, listed only: 005836d2, 006bb1e0, 0095a3c0, 0095a410, 009a73b0. Owner item: the 0x0095A3B0..0x0095A420 boundary split
  (0095a3d0 GetNextCirclePoint, 0095a3f0 GetPreviousCirclePoint are not manifest rows).
- 0054a510 + 0047cfc2 + 0047cfd3 (GetCameraSensitivity / GetSoundVolume / GetDialogueVolume, shape a: free fastcall -> member of the
  row's own model) and 00437470 / 00437490 (GetGamma / GetHUDAlpha, shape c): R491-6. Other rows emit pick-any inline copies of these
  PDB names from engine/CUserProfileManager.h's opt-in blocks; tools/objcensus.py retail (ready_held/evidence/r491_6_pk_copies_userprofile.txt):
  GetCameraSensitivity 1 copy EQ; GetDialogueVolume / GetSoundVolume 6 EQ + 4 BYTES_DIFF each (0x005FCE60, 0x004A2F10, 0x006286F0,
  0x005E78F0: 18-byte /O2 expansions v the 17-byte out-of-line retail body); GetGamma / GetHUDAlpha at 0x00439070 BYTES_DIFF.
  NEQ is research by R491-6, so the unit is held (ruling asked). Edits are ready in ready_held/rows/ (not gated).
- 0054a4f0 (GetMusicVolume): free fastcall on `char *`, no class model: needs a header opt-in (HEADER_EDITS.tsv) or a guarded model.
- 00919a30 (BoughtSomething AAE): `struct S` -> header class (r450b) and its 3 losers have no names and no named callers (alt492).
- 00a23c40 (+ loser 0066c610), 007ea290 (+ loser 00ac7030), 0049d8f0 (+ libpk loser 00c1c620 and its funclet includer 01212487),
  0081e7b0 (+ libpk loser 00c1d7f0): each loser needs a name first (research / libpk wave; leads in STATUS.tsv).
- 00b50c60 (SetEffectQuality): free fastcall on a stand-in struct -> member of CEngineWeatherRenderer with a by-reference
  CEngineVideoOptionsDef the row code reads into: class-type family (R489-3 / R491-4: T3 line).
- 00a63120 (DoUnlock EAE): needs the vfptr in place of an unused `_pad[4]` (R488-2 was a 2-row pilot); the old spelling is also defined
  by 0x009F2DC0 / 0x00A67410, whose table names (?Unlock@CSurface@@QBEXXZ / ?Unlock@CVolume@@QBEXXZ) are in both PDB sets: a natural
  3-row follow-up unit.
- 0079dcb0 (IsShieldActive): in T3_PORT_QUEUE (nf296, identity research, now answered by NF492); edit ready in ready_held/rows/.
- Already right (nothing to do at the owner): 006bb2c0, 00997da0, 007517b0, 006b74b0 (their Leaf / self is the PDB spelling).

## Tests
- Every renamed row's landed test is a standalone model and was left unedited (NF491 precedent): those tests still spell the old names
  (vland test PASS on all ACCEPT rows; 009897c0's test was the one that links the row object, LINK_FAIL, and that row is held).
- R491-1 header grep (whole word, rebuild/include) for every flipped / renamed member: the headers that declare them (CKeyboard.h,
  CMouse.h, CBankFileAsyncData.h, CTCCameraCollision.h, CAIGameCameraBase.h) already declare the NEW PDB spelling; no header declares an
  old spelling of a self's class; CConsole.h / CAFile.h / CTCWallMountEffects.h / CHeightMap.h / CGameMap.h declare none of them.
- Reservations: every ACCEPT row checked against RESERVED.tsv (CODEX31), T3_PORT_QUEUE.tsv and live locks before its lock; the two
  best-guess symbols each bind one table target (their own address).

## Hand-back layout
- batches/b1..b4 (land_scripted.py run dirs: rows/, orig/, tests/, head/payload.json, RESULTS.tsv, SELF_SYMBOLS.tsv, UNITS.tsv,
  TABLE_CHANGES.tsv, HAND_TABLE_CHANGES.tsv, evidence/); b1_hold, b3_hold (held rows with their gate evidence in the batch dir).
- ready_held/: edited but held rows (00a67420 + 00a67770, the CUserProfileManager unit, 00437470 / 00437490, 0079dcb0), the R491-6 pk
  evidence and the edit specs (spec_b*.py).
- STATUS.tsv, CATALOG.tsv (ACCEPT rows, plus held rows whose proven identity has a wrong label, marked `held`), DESCRIPTIVE.tsv,
  HEADER_EDITS.tsv, NOTES.md, tools/.

## Rulings needed
1. R491-6 with header-inline copies: other rows emit pick-any expansions of the SAME PDB member from a shared header. Either they are
   BYTES_EQUAL but the out-of-line self then makes a LNK4006 duplicate (009d5410 v 009d5bf0, as retail itself had one out-of-line copy
   and inline expansions), or some are BYTES_DIFF (18-byte /O2 shape v the 17-byte out-of-line retail body: CUserProfileManager unit
   0054a510 + 0047cfc2 + 0047cfd3; 00437470 / 00437490; not linked with definers here). May an out-of-line self land over pick-any
   header copies of its own PDB name (strong + pick-any, the linker keeps the strong one), or is every such row a hold?
2. 005826fa / 005836d2: may 0x005836D2 land its LEAN name IsLoadMenuReceivingInput (or a registered best guess) so 0x005826FA can take
   its proven QBE spelling without a duplicate definer?
3. 0049e350: an override in a secondary vftable (??_7CWorld@@6BCIDrawWorld@@@, CIDrawWorld at +4): hold as R488-5, or allow the
   single-vfptr local model since the bytes match?
4. Landed here without a specific ruling (they land only if accepted): (a) b2's shape, a member `__fastcall(void* edx)` with the edx slot
   unused becoming the PDB thiscall member, with the body respelled `x ? true : false` to keep the HEAD bytes (objgate ALL_EQ); (b) R487-1
   applied by analogy to plain loser renames whose HEAD model already names a header class (00a66ed0 CKeyboard -> CMouse, 007df3d0
   CTCCameraCollision -> CTCWallMountEffects, 008f5ee0 CGameMap -> CHeightMap; strict HP -> HP each). Shape (a), a free fastcall ->
   member of the row's own model, was not gated (its only candidates hit R491-6 or unnamed losers).
5. libpk loser names with only placeholder bindings (0x00C1D7F0 `CVtable_012b32a0`, 0x00C1C620 `CTarget_00c10d40`): the leads are
   CScriptModuleTimer::GetTotalFrames (its caller 0x00C1D850 is bound as CScriptModuleTimer::GetTotalTimeSeconds) and a CSoundTicker
   member (its callee 0x00C1C460 is bound as CSoundTicker::Update). Land those as vendor-rule best guesses, or leave to a libpk wave?
6. 0x00A67770 (T3 nf296) blocks 0x00A67420: release nf296 for these two (and 0x0079DCB0)?

## Housekeeping
- No git, nothing written under /home/user/FableDecomp, no header changes, no __asm. Removal only through clean.py (the first b2 dir,
  b2's evidence before the rerun, the five b2 .done markers, b2_hold after its restore).
- Jobs: one VC7.1 job at a time (two pre-censuses, chains b1, b2+b3, b2+b4); the four-variant cl compile in work/var ran while no chain
  was running. PIDs all mine; nothing killed.
- Locks: ACCEPT rows of b1..b4 (15) stay locked as NF493 for the landing; every HOLD row's lock was released by finalize491.
- Tools added: tools/facts493.py, edit493.py, catalog493.py, chain2_493.sh; tools/nf492/ holds copies of NF492's alt492 / lib492 / ev492.

## Correction (coordinator, 2026-11-29, HP3 ruling Q1)
The "18-byte /O2 v 17-byte retail" reading of the CUserProfileManager copies was wrong. The shared header body is right: under `#pragma optimize("s",on)` it is EQ at 0x0047CFC2 (17 B), and at /O2 it is EQ at 0x0054A510 (18 B). 0x0047CFC2 / 0x0047CFD3 come from a size-optimised TU (unaligned and back to back). The /O2 NEQ copies are mode-only, unreferenced emissions, exempt from R491-6. The GetGamma BYTES_DIFF came from an unoptimised census object; fresh builds with the catalog flags are EQ. Other R491-6 holds from this census may clear the same way (rebuild each copy with its row's catalog flags). Landed: batches/2026-11-29_landing_hp3_profile_*.
