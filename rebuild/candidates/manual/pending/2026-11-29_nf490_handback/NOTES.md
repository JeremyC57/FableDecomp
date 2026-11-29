# NF490 notes (2026-11-29): self fixes round 5 - pilots and the access-only rows (continuing NF488)

## Reading (lean, per BRIEF.md)
BRIEF.md; BRIEF_NF_BATCH.md top section + rulings NF480 .. end (R48x, r449d strict, R484-x, R486-x, R488-1..5); input/NOTES.md (NF488);
landing nf488_b1 README; access_fix.py docstring + the `--wide` / `--virtual` / edit code paths. GOTCHAS not read (no grep needed).

## Setup
NF488's tools: agentNF488 -> agentNF490 in every .py / .sh (originals in tools/orig488/), nf.py grade lock check NF488 -> NF490, mkb480's
lock owner -> NF490, pool486.py's "NF487 batch rows" glob -> $S/w22/agentNF489/batches/*/rows (the other agent). finalize490 / status490 /
track490 = the 488 scripts with NF490 strings. work/rsroot = symlinks to the repo's top-level entries (no .git). Pool recomputed
(pool486.py): 506 rows, 142 flipped, 364 open; NF489 batch rows: 18 (pool486 count; 18 again at hand-back across p1 / t1 / u1 / u2, none in my batches). Stay-off: reserved486.py (601 reserved / held, 5,481
T3_PORT_QUEUE mentions).

## Step 1: the empty define-block crash (6 rows) - fixed, rerun, all 6 hold on real causes
Cause: blocks.json keys `<header>|<macros>` mapped to `['', []]` (no landed includer uses exactly that macro set; scanspec486 kept the
key), so port488's `[l for l in lines if '#include' in l][-1]` raised IndexError ("list index out of range").
Fix (tools/port490.py = port488 + get_block / reparent_check): an empty or missing key is synthesized from its macros, each a landed
opt-in (defined alone on a `#define` line by >= 1 landed source, R483-5; witnesses in work/synth_blocks.tsv) + `#include "engine/<h>"`;
and a spec whose base is not the derived class's DIRECT (RTTI primary) base (rtti_bases.tsv) is refused (R484-5).
Re-spec (tools/spec490.py): 4 of the 6 had been scanned on an INDIRECT base (re-parent): 008c9f40 / 008ca310 (direct base
CCombatAction_GenericStrikeResponseBase), 008ec470 (CCreatureAction_RiseUp), 00bc65d0 (CEngineInternalPrimitiveOcclusionBase); the
other two (008c6b20, 008c0fb0) are on their direct base CCombatActionBase. Ran on the direct-base header with v0 (the original guards),
v1..v3 (guards + each of the 3 most common landed define sets of the direct header, filtered to the macros its chain tests), each with and
without CHAIN=1 BASEDROP=1 (work/port_g1*.tsv). No GEN crash remains; every row fails for a real cause:
- 008c6b20, 008c0fb0: row code calls stand-in methods (`GetCreature` undeclared once the stub is gone) / chain redefinitions of
  CCharString, CBaseIntelligentPointer (row-code holds, STANDIN_MEMBER-shaped);
- 008c9f40, 008ec470: CCombatActionBase.h needs CSoundPair / CThingCreatureBase that no landed define set of the direct header supplies
  (header-chain gap: a header / opt-in change);
- 008ca310: CDefPointer.h demands FABLE_RETAIL_DEF_CLASS_BASE, then chain redefinitions (no sizeof(base));
- 00bc65d0: row code names the stub `CEngineInternalPrimitiveBase` after the stub is replaced, and redefines CIVCountedPointeeBase.
No locks were taken for step 1. TRIAGE_GEN_SPLIT.tsv carries the outcome.

## Step 2: R488-1, the 5 empty-model (c) rows -> b1 (5 ACCEPT)
0075ee00 / 0075c940 / 0075fc10 (CTCCameraPoint{Scripted,DefinitionBase,ScriptedSpline}::IsLeafCriteriaMet), 00903680
(NTCScriptedControl::CActionStopScripting::GetActionName), 00b599c0 (CEngineLocalDetailGenerator::LoadNewScene). bcheck488 gen (`virtual`
on the self in the row's own EMPTY model, sizeof 1 -> 4: the vfptr only). Names: 00903680 / 00b599c0 pdb_sets both; the three
CTCCameraPoint rows are pdb_sets ONE (FableWin spells the U form; Ego_r is silent: it has no IsLeafCriteriaMet for those classes and no
rival) with the retail placement as the second source (own-class vftable slot 29: 01269b04 / 01269c84 / 0126a0bc), the D2 shape; R488-1
names these five rows. Gates: test precheck before the lock; lock.sh NF490; HEAD / new prechecks (clang NOWCHAR); vland HEAD v new at one
path 5/5 same grade (3 MATCH, 2 RELOCATION_MATCH, PASS); objgate ALL_EQ 5/5 (self rename only, `.drectve` / COMDAT equal, UND delta
empty); namegate484 NO_WORSE 5/5; pk OK; /FORCE link PASS (new self defined 5/5, old 0, duplicates 0 -> 0, NEW_UNRESOLVED 0) with the
planted duplicate control firing (LNK4006, evidence/link_control.txt); xrcheck 0 renames; strict r449d: 3 PASS -> PASS, 2
HEADER_POLICY -> HEADER_POLICY (0075fc10, 00b599c0); post490 new object DEFs the pool pdb_virtual 5/5; self census NONE 5/5 (candidates
0075c5f0, 0075daa0, 00b59a30, 00b59b60 compiled: none references the old self) with recall control RECALL_OK 5/5 (evidence/recall.txt).
**Test change (R490-3):** 00903680's landed test links the row object and declares its own `CCharString GetActionName() const;`, so the
first run graded the new row LINK_FAIL with the HEAD test; its model was respelt `virtual` (batches/b1/tests/00903680_test.cpp, clang
PASS) and the whole b1 chain rerun: RELOCATION_MATCH PASS (strict too).

## Step 6: research by script, no edits (tools/research490.py -> RESEARCH.tsv, work/research_neigh.tsv)
The 32 access-only rows whose PDB candidate another address already claims (catalog name or a landed self). Per address (row +
claimers): self, catalog name, RTTI label, rtti-vtables placements, length; the candidate's overload set in Ego_r / FableWin / Ego_d; and
an object-neighbourhood test: the Ego_r / FableWin per-object function lists give the candidate's object, and the 6 nearest landed
selves on each side of each retail address vote for their objects (retail keeps each .obj slice contiguous, no ICF).
- ROW_RIGHT 4 (RTTI slot or label + neighbourhood agree on the row): 0049e350 CWorld::DrawGetEnvironment (row in world.obj; claimer
  00c26280 sits in lib_3d_animation_util), 00697080 CAIGameCameraBase::GetControlAngleXY (game_camera_manager v engine_weather_renderer),
  00a61f40 CShaderBankStateBlock::Set (lib_shader_data_bank v engine_weather_renderer), 00a63120 CVertexBufferWin32::DoUnlock. The
  claimers' catalog names look wrong, but their right names are not known, so no NAME_FIXES line (two sources needed).
- LEAN_ROW 3 (neighbourhood only): 004167cd, 0081e7b0, 009d5410. LEAN_CLAIMER 14 (the claimer's neighbourhood is the candidate's
  object: the row is probably a different function or an inline copy; e.g. 00c1c620 / 01212487 v 0049d8f0 CWorld::SetAsPaused in
  world.obj, 00aacfb0 v 009897c0 UpdateFogColour in lib_shader_render_manager). UNRESOLVED 11: pairs inside one object
  (009ea620 / 009ea640 CConsole::CopyBackBufferToFrontBuffer, 00a668e0 / 00a66ed0 CKeyboard::AddMaintainedEventsToEventStore,
  006bb1e0 / 006bb2c0 IsDay, ...): call order / definition order or the donor call sites must decide (R481-11's method).
- Other-class slots (R486-3 lookup): 0055bde0, 0055bf10, 007eecf0, 008ecbe0: each slot's class DERIVES from the self's class
  (rtti_bases.tsv), so the slot is inherited (R482-2 holds). access_fix490 `--inherited-slot` generated 3 (0055bde0: no local model of
  CHoverable); layout490: 0055bf10 / 008ecbe0 SAME_FIELDS, 007eecf0 FIELD_MOVED (flat CTCBase, R490-6) -> see b5.
- Label naming a different member: 00beaa50 (self CEngineLandscapePatch::CanRelocateData, label and catalog CWaterPatchMesh::CanRelocateData,
  slot CWaterPatchMesh@012a8134:2): identity research, no flip (R488-3).
The ROW_RIGHT / LEAN_* verdicts are leads from a heuristic (placement + neighbourhood vote) with no control run, not findings.
Nothing here was applied.

## Step 5: R488-3, the access-only rows -> b3 (49 ACCEPT, 1 HOLD), b4 (see below)
What access_fix's "RTTI agreement" compares: in the `--wide` stage a virtual target g is accepted only when
ghidra_out/labels_rtti_port.tsv labels the row's address with exactly g (`rtti.get(a) != g` -> "virtual without RTTI agreement").
tools/access_fix490.py (= access_fix488 + switches): `--slot-identity` (R488-3): no label -> accept when SELF_EDIT_CLASSES'
retail_vftable_slots (rtti-vtables.tsv placements) name the self's own class AND g is in both PDB name sets; a label that names a
different member -> skip "identity research" (1 row: 00beaa50, label CWaterPatchMesh::CanRelocateData); `--label-line` (the 10
line-start rows: an access label, or a one-line model's earlier members, before the declaration on its line); `--base-clause` (the 20
base-clause rows: generated, the layout check decides); `--ns-scope` (one enclosing namespace, never a nested class: the "nested scope"
skip hid ~50 own-class-slot rows, NUISystem / NThingShot / NCameraModes). Dry run (work/acc_n2, no compile) over the 337 rows:
101 GENERATED; 13 have T3_PORT_QUEUE mentions (stay off) -> 88.
**Layout (tools/layout490.py, field-wise, before any lock):** 77 SAME_FIELDS, 11 FIELD_MOVED (a local base model without a vfptr: the
derived class gains one at +0, R490-6) -> held; 00548790 (NF489's p1 row) dropped -> 76. **Prechecks:** tests 74 PASS + 2 D1 (008ea9f0 clang fails only in VC7.1 headers,
009a5a50 own-file clang error; both `cl /Zs` PASS, R486-2 / D1, and both grade PASS at HEAD); sources: 5 FAIL -> held, released
(004c7bf0 / 00644179 / 00802420: the PDB-const body calls a non-const member of the row's model, R490-5; 006f9ac0 / 006f9b50: the HEAD
source itself fails clang in its own file). 71 rows locked and batched: b3 = 50, b4 = 21.
Landed tests: none needed a change (vland new graded every unchanged HEAD test PASS: the behaviour tests re-define the body over their
own stand-ins, so the self respell does not reach them).
**b3 gates (50):** vland HEAD v new at one path 50/50 same grade (13 MATCH, 37 RELOCATION_MATCH, all PASS); objgate ALL_EQ 50/50
(self rename only; `.drectve` / COMDAT equal, UND delta empty); namegate484 NO_WORSE 50/50; pk OK (BAD 0); /FORCE link PASS (new self
defined 50/50, old 0, duplicates 0 -> 0, NEW_UNRESOLVED 0) + planted control fired (LNK4006); xrcheck 0 renames; strict r449d 41
HEADER_POLICY -> HEADER_POLICY, 9 PASS -> PASS (no PASS -> HEADER_POLICY); post490 (selfren-keyed) new object DEFs the new self 50/50;
self census (censuscand490 + census483: 169 HEAD census objects compiled, no locks) 49 NONE, 1 REFS; recall RECALL_OK 50/50.
**b3 HOLD:** 008527f0 (NCameraModes::CScriptModuleConversationBase::IsThingsOk QB -> IB): 008529d0's HEAD object DEFs the old self (an
inline copy in its own model): a unit with 008529d0; moved to batches/b3/held/, lock released.
b3 letter changes: QA->MA 19, UA->MA 19, QA->AA 4, QA->QB 2, QA->UB 2, QA->EA 1, QA->IA 1, QB->MB 1, QB->IB 1.
**b4 gates (21):** vland 21/21 RELOCATION_MATCH PASS both sides (008ea9f0 / 009a5a50 with their /Zs-prechecked HEAD tests); objgate
ALL_EQ 21/21; namegate484 NO_WORSE 21/21; pk OK; link PASS (new self defined 21/21, old 0) + control fired; xrcheck 0; strict 21
HEADER_POLICY -> HEADER_POLICY; post490 21/21; self census 19 NONE, 2 REFS; recall RECALL_OK 19/19 (ACCEPT rows).
**b4 HOLD (2, caller units):** 00a63db0 CGenericVarRef::ReadFromParserAsBool (QA -> AA) and 00a64230 CGenericVar::ReadFromParserAsBool
(QA -> IA): the HEAD objects of their callers 00a63fc0 / 00a64360 (ReadFromParser) reference the old self (UND), although
reloc_bindings.tsv has no line for it: each is a unit with its caller (unit_fix rule); held, locks released.
b4 letter changes (21): QA->MA 9, QA->UB 2, QA->EA 2, QA->AA 2, UA->MA 1, QB->MB 1, UA->EA 1, QA->MB 1, SI->CI 1, QA->IA 1.
Rows not batched (see ACCESS_TRIAGE.tsv nf490_outcome): 71 no label and no own-class slot (identity not established), 48 reserved in
T3_PORT_QUEUE (+13 generated rows with a T3 mention), 32 table-binder units (the unit_fix route, not attempted), 32 identity (step 6), 32
"no leading vptr slot" (a model with neither a vfptr nor a leading pad / vptr stand-in: the R488-2 shape), 11 FIELD_MOVED, 5 precheck,
the rest single reasons.

## Step 3: R488-2 pilot (census only, no locks): 008db240 DIFF, 0075d8f0 ALL_EQ as a variant -> rulings
- 008db240 (NCreatureMode::CModeDragonLanded::FrameUpdate): `void* _vptr` dropped from the row's CModeBase model, `virtual` on the self
  (work/p2/008db240.cpp). layout490: every named field keeps its offset (Owner +4, PTarget +0x74, UseHeadTurning +0x7C, sizeof 128) but
  `base moved NCreatureMode::CModeBase 0->4`: a non-polymorphic base goes behind the derived vfptr. VC7.1 census: DIFFER 553 v 543
  bytes, objsec DIFF (every later relocation shifts: the qualified CModeBase::FrameUpdate call now adjusts this). R488-2 as worded
  fails on this row -> R490-2.
- 0075d8f0 (CTCCameraPointShapeActivationBase::IsLeafCriteriaMet): the +0 stand-in is in the SHARED CTCBase.h flat branch, so the
  ruled drop is a header edit. Variant (census only): `#define FABLE_RETAIL_CTCBASE` (landed opt-in, the polymorphic retail branch)
  before the existing include + `virtual` on the self (work/p2/0075d8f0.cpp): layout490 fields equal (only the retail branch's
  CBaseClassNonCopyable / CBaseClass bases appear at +0), VC7.1 census RELOCATION_MATCH both, objsec ALL_EQ under the self rename.
  Not locked or landed (CTCBase is not the direct base: R484-5) -> R490-1.

## Step 4: R488-4 pilot (census only, no locks): the field move is byte-neutral on 2 rows
The move alone (no flip): the stand-in base field leaves the base model and enters the derived local model at the same offset under its
PDB name and PDB type (struct_layouts_egor.tsv); row code reads it through the derived class.
- 004e0a4e: CDefClassBase::field28 (unsigned int) -> CBoastingPodiumDef::HeroOnPodiumRadius (float @0x28); the copy reads
  `static_cast<const CBoastingPodiumDef*>(src)->HeroOnPodiumRadius`. VC7.1 census RELOCATION_MATCH both, objsec ALL_EQ (VC7.1 copies
  the float through an integer register: the PDB type does not change bytes here).
- 005db3b0: CAnimComponentBase f8 / f9 / fd -> CAnimComponentCombatFlourishTargetOffset::TargetOffset (bool @8) and TargetOffsetVector
  (C2DVector @9, engine/C2DVector.h, pack(1) kept). MATCH both, objsec ALL_EQ.
- 004ebbf2: not run: CAnimatingObjectDef::Animation @0x28 is a CAnimationSet (header class) and the row calls SubMember::Copy on it:
  the move needs CAnimationSet's member as callee (a class-port step) -> hold.
Not landed this round (a field move changes no symbol; it is the first half of the route-B port of these rows); next: port490 on the
moved models (the stub base can then be replaced by CDefClassBase.h / CAnimComponentBase.h without a stand-in field left).

## b5 (2 ACCEPT): the R486-3 inherited-slot rows (R490-4 asks to confirm the reading)
008ecbe0 CTCDegradableBase::OnInitialActivate (QA -> MA; slot CTCDegradableBarrier@0126a6a4:6) and 0055bf10 NUISystem::CHoverable::
UpdateHovering (QA -> MA; slot NUISystem::CMenuEntry@0124662c:145): access_fix490 `--inherited-slot`, both PDB sets, no label,
layout490 SAME_FIELDS; neither PDB set (nor Ego_d) has an override of the method on the slot's derived class
(CTCDegradableBarrier::OnInitialActivate / NUISystem::CMenuEntry::UpdateHovering: none), so the address is the base member. 0055bf10's test fails clang only in VC7.1 `<functional>` (D1): `cl /Zs` PASS in an earlier call, HEAD grades
PASS. Gates: vland RELOCATION_MATCH PASS both; objgate ALL_EQ 2/2; namegate484 NO_WORSE; pk OK; link PASS (new self 2/2, old 0) +
control fired; xrcheck 0; strict HEADER_POLICY -> HEADER_POLICY; post490; self census NONE 2/2 (6 candidates compiled); RECALL_OK 2/2.

## Tracker dry run (sandbox482 HEAD v b1 + b3 + b4 + b5, trackdiff482; evidence/TRACKER_EFFECT.tsv)
agree_pdb 31,267 -> 31,339 (+72), T3 19,855 -> 19,838 (-17), done 36,332 -> 36,404 (56.61% -> 56.72%). Exactly the 75 ACCEPT addresses
change: 58 agree_unverified -> agree_pdb, 14 rtti_identified -> agree_pdb, 3 split_unknown -> split_fixable (007eed20, 0085cfe0,
008ea9f0: the self is now the PDB name; another caller still binds an older stand-in spelling, a T1 caller respell).

## Totals
ACCEPT 75 (b1 5, b3 49, b4 19, b5 2), held inside batches 3 (008527f0, 00a63db0, 00a64230: units), locks kept on the 75 (LOCKS.txt),
every other lock claimed this round released (5 precheck failures, 3 batch holds). STATUS.tsv: 353 entries (75 done, 216
skipped-hold, 62 skipped-stayoff). No header change, no table change, no `; target` mark, no __asm, no NAME_FIXES, nothing rejected.

## Slips
- The b1 chain ran first with the HEAD test of 00903680 (new LINK_FAIL); fixed by the test-model mirror and a full rerun (R490-3).
- finalize490 does not read the self census: the 3 REFS rows were ACCEPT until post490 ran with a holds file (work/holds_b3.tsv /
  holds_b4.tsv). The hold is the gate of record; RESULTS / CHECKS carry it.
- A few clang-only steps (layout490 on 3 rows, pilot / b5 prechecks) ran while a VC7.1 chain was up (light, but against "one heavy job").
- access_fix490 dry runs and research490 (Python only) ran in the background alongside VC7.1 chains.
- The self-census candidates (169 for b3, 25 for b4, 6 for b5, 4 for b1: HEAD sources of other landed rows, compiled by census483 with
  no locks) had no clang precheck of their own (census compiles, never graded or handed back).

## Where to resume
1. Rulings R490-1..7 (RULINGS_NEEDED.tsv). On R490-1 yes: 0075d8f0 is census-clean (work/p2/0075d8f0.cpp). On R490-7: port490 on the
   moved models of 004e0a4e / 005db3b0 (work/p4/).
2. The 3 unit holds (008527f0 + 008529d0; 00a63db0 + 00a63fc0; 00a64230 + 00a64360) and the 32 table-binder units through unit_fix.py.
3. The 32 "no leading vptr slot" access rows and the 11 FIELD_MOVED rows wait on R490-1 / R490-2 / R490-6.
4. The identity research rows (RESEARCH.tsv): UNRESOLVED pairs by call / definition order (R481-11's method).

## Hand-back set
batches/b1 (5), b3 (49 + 1 held), b4 (19 + 2 held), b5 (2): rows/, orig/ (rows + tests), tests/ (b1: 00903680 only), head/payload.json,
RESULTS.tsv, CHECKS.tsv, SELF_SYMBOLS.tsv, UNITS.tsv, TABLE_CHANGES.tsv / HAND_TABLE_CHANGES.tsv (empty), CATEGORY.tsv, route.txt,
selfren.tsv (ACCEPT rows), held/ + rows_held.txt, evidence/ (objgate, namegate, pk, link + link_control, xrcheck, selfcensus, recall,
layout/). No b2 (the batch name was not used). The recheck oracles stay in work/p_<b>h/ (retail bytes, not handed back).
STATUS.tsv, TRIAGE.tsv / TRIAGE_GEN_SPLIT.tsv / ACCESS_TRIAGE.tsv (carried forward + nf490 column), RESEARCH.tsv, RULINGS_NEEDED.tsv
(R490-1..7), NAME_FIXES.tsv / REJECTED.tsv (header only), LESSONS.md, LOCKS.txt (75), evidence/TRACKER_EFFECT.tsv + summaries, tools/.
Pilot sources + census results: evidence/pilots/ (also work/p2, work/p4); step-1 generator runs: evidence/port_g1*.tsv, synth_blocks.tsv.
