# NF536 notes (2026-11-30)

Folder: /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF536 (A). Lock owner NF536.
Tools: NF534's tools/, hptools/, tracker/, hp18tools/ copied (agentNF534 -> agentNF536, W501_OWNER NF536, fin531 reason stamp NF536). New:
tools/probe536.sh (compile-only probe + pk --addrs), tools/screen536.py (screen534 + NF534 / NF535 rows and locks excluded, lock owner NF536),
tools/pkcheck536.py (land_check stage_pk's logic on the pk text outputs), work/job_*.sh (one sequential heavy job at a time).

## HEAD
- Coordinator "HEAD moved" (2494821bee, NF534's 8 rows landed, agree_pdb 32,184). base1 taken after it (work/trk/base1): REPO_STABLE, agree_pdb
  32,184 = the coordinator's figure. Every orig/ copy and every graded run is from after the move. root_head / inc_head are symlink trees of that tree.

## Item 1 (F534-1 / F534-2): measured, nothing landable without a ruling (RULINGS_NEEDED NF536-1)
- 0x0056E330 probed twice (held_rows/item1, compile-only + pk --addrs):
  - Form A (slot 0 = virtual dtor; CBase `virtual ~CBase()`, CCameraPointModeBase `protected: virtual ~CCameraPointModeBase();`, CSnapToPoint
    `virtual ~CSnapToPoint() { }`): the ctor stores the base vftable, so the object defines ??_GCCameraPointModeBase@NCameraModes@@MAEPAXI@Z, 30 bytes,
    NEQ at 0x0056E2F0 (land_check stage_pk: gained, not EQ, at a table address). ??_GCSnapToPoint EQ at 0x0056E3E0.
  - Form B (base dtor inline in the row): that ??_G reads EQ 49/49, but the object then defines a pick-any ??1CCameraPointModeBase (against
    0x0056E2D0's strong definition) and a NEQ ??1CIntelligentPointer@@QAE@XZ at 0x00A01C10.
- 0x00761F40 (header port, batches/R1): leaf raw-equal 208/208, vland RELOCATION_MATCH HEAD and new; the object gains ??_GCShape@NShape@@UAEPAXI@Z
  30 bytes NEQ against 0x00764FC0 (63 B; no table / self_symbols line, so stage_pk would only note it) and ??_GCTrack EQ at 0x007650D0.
- Census (evidence/item1, 84 landed objects naming CCameraPointModeBase / CSnapToPoint or NShape classes, compiled at HEAD, pk --addrs): no landed object
  emits a NEQ copy of either base ??_G today; vftable emitters listed in census_vftables.txt.
- 0x0069DF80 not probed: same base ??_G, and its own slot 0 target 0x0069E6E0 is the stand-in ?CTrack_scalar_deleting_destructor@@YIPAXPAUCTrack@@HI@Z
  (retail: implicit destructor, no vptr store), R527-1 (F536-1). Both camera ctor selfs are stand-ins too (F536-2).

## Item 2 (ctor families): 2 of 6 CDraw ctors ported; CEnginePrimitiveManager family blocked on folded slot targets
- CDrawHealth 0x0064E1E4 / CDrawStamina 0x0064E24F onto their headers (B1). Slots 0 / 1 of the emitted vftables are ClearPrimitivesIfNecessary /
  ClearPrimitives (retail 0x0125A60C / 0x0125A618; the slot reader reads both pairs other_witness self). The others: F536-4..7.
- The five CEnginePrimitiveManager* ctors: not probed (F536-3, RULINGS_NEEDED NF536-2): every retail vftable carries the folded stand-in targets
  0x00B38810 / 0x00B38820 (R527-1, NF520).
- F536-8 (name fix found on the way): descriptive ?ClearGraphics@CStatBar@NPlayerGui@@UAEXXZ at 0x00645F8D; both PDBs name the slot ClearPrimitiveHandles.

## Item 3: F534-4 and the screen singles
- screen536 on base1: 214 P6 rows below CF -> 71 pass (NF534's 80 minus its landed / held rows and NF535's locks).
- 0x006403A0 onto CEngineManager.h + CIEngine.h: vland HEADER_POLICY -> MATCH.
- 13 singles probed, 11 ported: 0x00A5AFA0 (header port, HEADER_POLICY -> MATCH) and 10 row-local respells under NF533-1 (the header's declaration
  mangles to the new self, or no header declares the member). Held: 0x00A763F0 (bool operator== DIFFER 113 v 116, F536-9) and 0x00B2AE60 (passed
  every gate in B1 run 1, then the binder census found the landed 0x00B2B9B0 defining its new self as an inline / noinline pick-any copy, EQ at
  0x00B2AE60: the row's strong definition reads +1 duplicate against it, F536-12, held_rows/b1_00b2ae60).

## Batch B1 (15 rows, one unit each): all gates run
- Run 1 gated 16 rows; the binder census (16 binder objects compiled, evidence/census/binder_objects.txt) then found 0x00B2B9B0 defining
  0x00B2AE60's new self, so 0x00B2AE60 left the batch and the link and tracker were rerun on the 15 (run 2; run 1's in evidence/*/run1_16rows).
  Per-row evidence for the 15 is unchanged between runs (each row is its own unit and object).
- vland strict HEAD v new (root_head): 4 rows HEADER_POLICY -> MATCH / RELOCATION_MATCH (0x006403A0, 0x0064E1E4, 0x0064E24F, 0x00A5AFA0), 11 rows
  HEADER_POLICY both (row-local models, not worse); non-strict RELOCATION_MATCH PASS HEAD and new for those 11 (evidence/vland, work/B1/gns).
- Leaf raw-equal 15/15 (objcmp); .drectve equal 15/15 (run-1 files also list the held 0x00B2AE60).
- pk_all --leaf --addrs new and HEAD (evidence/pk; STAGE_PK.txt = land_check's stage_pk logic): 0 findings; 3 reach-only NEQ copies that HEAD's object
  has NEQ too (debt): ??1?$vector@VCEnginePrimitiveHandle@@...@QAE@XZ at 0x00440C40 (0x0064E1E4, 0x0064E24F: the TUs are `#pragma optimize("s")`),
  ??_GC3DMeshObject@@UAEPAXI@Z at 0x004C3250 (0x00A36E70). Gained copies with a table address read EQ (0x006403A0's STLport list iterator copies at
  0x0041C780 / 0x0041C7A0 / 0x0041C7C0, landed definers in X); every other gained copy is NOADDR leafref n / reach n (STLport vector instantiations
  of CIntelligentPointer<NParticleEngine::CParticleEmitter>, ?End@CDummyObjectMap@@QBE...: row-local, no binding, no declaration-only use elsewhere).
- Definer link run 2 (EXPECT first, evidence/link): unit 0 added (2 pre-existing duplicates among the X emitters, unchanged); control exactly +1
  (planted strong ?AddMap@CEngineManager@@QAEXJ@Z). X = the 32 CDraw emitters + the 3 STLport list definers + every binder of a new self + 0x00B2B9B0.
- Slots (witness501s slots_obj + derive v base1): new objects' slot pairs: CDrawHealth / CDrawStamina both slots other_witness self; 0x00957750's
  ??_E?$CIntelligentPointer@$$CBVCThing@@ and 0x00A36E70's ??_EC3DMeshObject other_witness self; 0x0044C503 / 0x00453E2D emit ?v00 slot 0
  (other_spelling): unchanged emitter-model debt (the respell does not touch the row-local vftable; HEAD emits the same), not added (DEBT; the
  0x00453E2D slot-0 target 0x004549CE has a stand-in self, R527-1).
- Table (evidence/rederive.txt): every line the rows witness re-derived. TABLE add 1 (the PDB one-argument resize of vector<CIntelligentPointer<
  NParticleEngine::CParticleEmitter> > -> 0x00657037, witness 0x0064E1E4); HAND rewitness 1 (?Resize@CRetailEmitterVector@NPlayerGui@@QAEXJ@Z ->
  0x00657037, 0064e1e4 -> 00651a7e: 0x00651A7E / 0x00652F0A / 0x0065431D still emit it, llvm-nm U). apply_table --dry: misses 0, multi 21 = 21.
- Census: old spellings: no table line for any old self; source census (evidence/census/oldspell_sources.txt) finds no landed object emitting an old
  self (the hits are other classes' members or declaration-only), except ?Resize@CRetailEmitterVector (rewitnessed, above). New selfs (R508-2, widened
  on the advisor's review): 243 HEAD objects (79 more sources naming each new self's member / class, incl. every CArenaCreatureDef source for an
  implicit ??4 and every C3DMeshObject( / CCombatAbility*( source for inline ctor copies, + the 16 binders and all earlier census objects):
  0 definers of the 16 new selfs (evidence/census/newself_definers.txt). The binder census is what found 0x00B2B9B0 (held 0x00B2AE60).
- name_gate: 4 rows FAIL -> PASS (0x006403A0, 0x0064E1E4, 0x0064E24F, 0x00A5AFA0), the rest one finding fewer each (the self line); the remaining
  findings are HEAD's (SHARED_HEADER_AVAILABLE / LOCAL_CLASS), like for like.
- Layout (layout523): SAME x11 (of the 15); DIFF 0x006403A0 (CEngineManager view 8 -> 0x14, header-asserted; Engines +4 unchanged; NF531-2), 0x00A5AFA0
  (packed 0x26 view -> 0x28 asserted; Opened +0x24 / BufferValid +0x25 unchanged; NF531-2), 0x0064E1E4 / 0x0064E24F (names / types only, equal
  offsets and sizeof).
- Tracker run 2 (EXPECT first): u_B1b v base1: 15 SPLIT_CLOSED (split_fixable -> agree_pdb), 32,184 -> 32,199 (run 1 with 16: 32,200). trkdiff lists one NEW_SPLIT: 0x00657037
  split_unknown -> split_fixable, 3 -> 4 spellings: the PDB one-argument resize enters (Ego_r / FableWin) beside the stand-ins (as stated in the
  EXPECT; R495-2 counts). It was already a split; it becomes fixable (its self ?resize@?$vector@V?$CIntelligentPointer@VCParticleEmitter@@@@@std@@QAEXI@Z
  is the stand-in to respell next).
- Tests: every B1 row has a self-contained HEAD test (no test includes its row's source): left as RHP30-2 debt; no edited test.
- Hash-keyed lists: datum_witnesses / einit_anchors / einit_thunks / descriptive_names name none of the rows.

## Stop rule
- 15 ported (>= 15): the stop rule was not reached, narrowly. Probe batch closed at about 25 compiles of 40. The remaining screen passes are mostly
  large row-local models (C3DMesh2, CAnimateThing, CDefinitionManager, CCombatManager) or need header declarations (FOLLOWUPS).

## Batch R1 (0x00761F40, ruling-dependent: RULINGS_NEEDED NF536-1)
- vland RELOCATION_MATCH HEAD and new (strict: HEAD's local models pass strict too); leaf raw-equal 208/208; .drectve equal.
- pk --addrs: gained ??_GCShape@NShape@@UAEPAXI@Z 30 B NEQ at 0x00764FC0 (the ruling question; pkcheck536 flags it BAD); ??_GCTrack EQ at 0x007650D0;
  ??1?$vector<C3DVector> EQ at 0x004DCFBB; STLport helpers NOADDR leafref n / reach n.
- Link (EXPECT first): unit 0 added; control exactly +1 (the planted strong ctor). Slots: all 12 read with retail's names (CShape slots 0-5 incl.
  three __purecall, CTrack slots 0-5); one missing pair ??_ECTrack@NShape@@UAEPAXI@Z -> 0x007650D0 is the TABLE add; apply_table --dry: misses 0,
  multi 21 = 21. Rederive: ??_7CTrack@NShape@@6B@ reproduces. name_gate FAIL(7) -> FAIL(1) (LOCAL_CLASS CTrack, as the landed 0x007650D0).
  Layout DIFF names / types only (sizeof 40 both, TrackTraverser +0x20 / TrackLength +0x24 equal).
- Tracker u_R1 v base1: 0x00761F40 SPLIT_CLOSED -> agree_pdb, 0x007650D0 CHANGED (+1 witness, stays agree_pdb), 0 NEW_SPLIT (32,184 -> 32,185).

## Rows that go beyond an access / parameter-type respell (flagged for the lander)
- 0x00950A30 adds the nested `enum EDragonState { };` (no enumerators: their names are in neither PDB) to the row-local model and casts 0 / 5.
- 0x0097D980 changes the result type to EAIActionReturn and adds `#include "engine/EAIAction.h"` (the enumerators AI_ACTION_TERMINATE_PROCESS = 1,
  AI_ACTION_IN_PROGRESS = 4 are the PDB enum's); the bytes are unchanged.
- 0x00A2E920 also makes its callee LowerBound const (QAE -> QBE), which reproduces the table line already recorded under this row
  (?LowerBound@CDummyObjectMap@@QBE... -> 0x00A31790, witness 0x00A2E920); the QAE spelling stays bound by 0x00A2ED10, which also defines that
  QAE body locally.

## How firm the count is
- 15 ported, exactly the stop-rule threshold. Contingent: 0x0064E1E4 / 0x0064E24F on RULINGS_NEEDED NF536-3 (0x00657037 spelling count 3 -> 4);
  0x00F25F10 / 0x00A36E70 / 0x00453E2D / 0x0044C503 rest on NF533-1's "no header declares the member" branch. If NF536-3 is refused, B1 is 13
  rows and the stop rule is reached. R1 (0x00761F40) is not counted.
- FAMILY_YIELD's "need header declarations" for skipped singles means the HEADER declares no member at all for 0x00640320 (OnUpdate),
  0x00B50C80 and 0x00B67780 (screen hdr_declares n); under NF533-1's no-header branch those could be row-local respells too, but they were not probed.

## Close-out
- orig/: all 32 files (16 sources + 16 tests, B1 and R1) cmp-equal to the tree at hand-back; the repo stamp (build_candidates.ps1 + the four oracle
  tables) still equals base1's (4d2d6fdb..., REPO_STABLE) at hand-back, taken while NF535's landing had started (no new base taken, as asked).
- Locks: every row locked (item 1, B1, held 0x00A763F0 / 0x00B2AE60, R1) released (LOCKS.txt).
