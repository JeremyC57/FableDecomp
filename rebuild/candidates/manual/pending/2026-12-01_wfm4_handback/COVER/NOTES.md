# wfm4 COVER: 0x0097A1B0 CAIStateGroup_CreatureTakeCover::MoveFromCoverToFiringPosition (owner WM4COVER)

Landing order: the run dir `UNITS/COVER` (one unit, `0097b3f0`: the owner 0x0097B3F0, no header change), then `NEW/` (0x0097A1B0)
with verify_and_land. Every NEW gate was graded with the unit's owner source in place of HEAD's where the gate reads more than the row's
own object (definer link, tracker).

## Two blockers (V1), both fixed by hand

### 1. Pick-any `??0CCreatureAction_JumpOutFromCover` beside a NoDuplicates owner (R-WFM2-DUP)
- What differed: HEAD owner 0x0097B3F0 defines `FABLE_RETAIL_JUMP_OUT_FROM_COVER_OWNER_PASS30`, so engine/CCreatureAction_JumpOutFromCover.h
  gives it only the declaration and the row writes the constructor out of line: VC7.1 emits it as a NoDuplicates COMDAT. The new row
  includes the header without that macro, sees the in-class inline body, and (VC7.1 does not inline it: retail calls it out of line at
  0x0097A546 too) emits it as a pick-any COMDAT. Both objects in one link give LNK2005. No HEAD object carried that pair before, so
  R-WFM2-DUP makes it a hold until the owner is ported.
- Source change (owner, unit COVER): drop the `_OWNER_PASS30` define and the out-of-line definition. The row now sees the header's inline
  body, which is the same text (`: CCombatActionBase(creature, target, 150, GetSoundPair(creature, "SWORD_SWING")), JumpDirection(direction) {}`),
  and an anonymous-namespace helper constructs one action from it (GOTCHAS nf86 / nf88; the local-object form of landed 0x00B9C110), so
  VC7.1 emits the constructor out of line as a pick-any COMDAT, like every includer.
- First probe, first try: the helper did not inline the constructor. Object HEAD v new (symcmp, every external symbol):
  - leaf `??0CCreatureAction_JumpOutFromCover@@QAE@AAVCThingCreatureBase@@0ABVC3DVector@@@Z`: RAW_EQUAL, 117 bytes, 6 relocations,
    selection NoDuplicates -> Any;
  - `??0C3DVector@@QAE@ABV0@@Z`, the vftable `??_7CCreatureAction_JumpOutFromCover@@6B@` (324 B section, 81 relocations), the
    `SWORD_SWING` string, `??_GCCreatureAction_JumpOutFromCover@@UAEPAXI@Z`: RAW_EQUAL, same selection;
  - gained: the 45-byte helper `?ReferenceJumpOutFromCoverCtor@?A0x...` (per-TU namespace, never called) and the 5-byte pick-any
    `??1CCreatureAction_JumpOutFromCover@@UAE@XZ` (the local's implicit destructor; pk `leafref n, reach n`, NOADDR: R524-1 allows it, and
    the new row's object emits the same copy).
- The header keeps its `_OWNER_PASS30` branch (no header diff); after this unit no row defines that macro (census: only the owner row
  and its test did). FOLLOWUPS F-WM4COVER-3 queues the dead branch for the header lane.
- Owner test: drops the owner define and its own out-of-line copy of the constructor, so it drives the header's inline body (the row's
  code) through the same instrumented stubs (CCombatActionBase ctor, GetSoundPair, CCharString). PASS.

### 2. MIN / MAX_JUMP_OUT_DISTANCE data order (V1 finding)
- What differed: the draft declared MIN then MAX; VC7.1 lays the two file-scope constants out in declaration order, so the object had
  MIN at `.rdata` +0 and MAX at +4. Retail (datum read): MAX 1.2f at 0x01298860, MIN 0.8f at 0x01298864; the leaf's `fcom` at
  0x0097A4E3 (+0x335) reads MIN and the `fcomp` at 0x0097A4F0 (+0x342) reads MAX. The relocation grade masks targets, so it read
  RELOCATION_MATCH either way; a whole-image link would put them the wrong way round.
- Source change: declare MAX first, in the row and in the test (two lines each). Object now: `_MAX_JUMP_OUT_DISTANCE` at +0,
  `_MIN_JUMP_OUT_DISTANCE` at +4; relocation +0x335 -> MIN, +0x342 -> MAX, as retail. Grades unchanged (RELOCATION_MATCH PASS both).

## Other source changes in the row
- Row documentation added: the line 1 summary, Retail, Name, Callees and the data-order comment.
- The dead `#define FABLE_RETAIL_CCOMBATACTIONBASE` is removed from the row and the test (F-WFM2P1-7: no header reads it). This was its own
  change and its own grade. RM PASS in both modes, and the object is symbol-for-symbol RAW_EQUAL (50 / 50) to the swap-only object.
- Otherwise the code is the wfm2 P1 text.

## Test (R-WFM4-1)
- The test compiles the row body verbatim with the row's 75 defines and includes, all identical (checked by script).
- It drives the body through instrumented stubs of the externals only: GetFocalPos, GetPos, GetPhysicsMeshObject /
  GetPointIntersectionFromTo, the three AIAction_* calls, the CCombatActionBase ctor and GetSoundPair, and CCharString.
- The state group, brain, creature, target and cover are raw storage at the retail offsets the engine headers give. There is no
  test-local class modelling a header class.
- 86,400 cases. The checks cover:
  - the return value;
  - the probe count, yield count, action count and jump-v-strafe choice;
  - TimingCritical set during the move and cleared on every exit;
  - the bisected aim point against a closed-form prediction;
  - the jump direction at +0x114;
  - ctor and sound counts.
- Three mutations of the pasted body make it FAIL:
  - m1: drop `TimingCritical = false` on the death exit;
  - m2: swap the jump window;
  - m3: widen the bisection tolerance.
  The base PASSes.

## Names
- Self: Ego_r + FableWin `?MoveFromCoverToFiringPosition@CAIStateGroup_CreatureTakeCover@@AAE_NABVC3DVector@@ABV?$CIntelligentPointer@$$CBVCThing@@@@@Z`.
- Owner self unchanged: `??0CCreatureAction_JumpOutFromCover@@QAE@AAVCThingCreatureBase@@0ABVC3DVector@@@Z` (agree_pdb).
- The two data names are one-source (R-WFM4-3): the only source is the Codex pass 30 hand-back's claim of a PDB S_LDATA32 record; the
  three lane name sets have 0 hits for JUMP_OUT and the PDBs are not on this lane. They go in
  DESCRIPTIVE.tsv with basis `one-source:codex-p30-pdb-ldata-claim`, and FOLLOWUPS F-WM4COVER-1 asks for the PDB re-read. The object
  spells them `_MAX_JUMP_OUT_DISTANCE` / `_MIN_JUMP_OUT_DISTANCE` (VC7.1's spelling of an internal-linkage const), copied from
  name_gate's own output.
- `?TWO_PI@@3NB` at 0x0124F2B8: DEBT, not FAIL. The split is old (table: `?TWO_PI@@3NB` witness 0x00853830, `_TWO_PI` witness
  0x008185B0); the row reuses the first spelling, so the count stays 2. No PDB set spells it. DEBT.tsv names both binders.
- No `Unproven` / `VirtualNN_` / `_<addr>` spelling anywhere in the unit or the row.

## Gates
See GATES.md. In short:
- RM PASS in both modes for both rows;
- name_gate PASS (NEW with DESCRIPTIVE.tsv) and PASS -> PASS (owner);
- pk 0 NEQ; definer link B adds 0, control +1;
- tracker: exactly the 2 expected moves, 0 new splits;
- `apply_table --dry`: misses 0, multi-target 21 -> 21.

## What I did not do, and why
- The header's dead owner branch stays (no header diff in this unit); it is FOLLOWUPS F-WM4COVER-3.
- The landed row-local models of the class (0x0097B4C0 / 0x0097B620 / 0x0097B5F0) are outside the unit (F-WM4COVER-4). 0x0097B4C0's
  stand-in self is F-WM4COVER-2.
- The 7 other-spelling slot pairs are withheld under R527-1 (DEBT, F-WM4COVER-5).
