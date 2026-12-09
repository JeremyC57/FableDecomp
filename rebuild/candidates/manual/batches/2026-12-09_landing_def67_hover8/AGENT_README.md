# run hover8 (agent DEF67, 2026-12-09): 0x008EA9F0 NCreatureMode::CModeHoverBase::UpdateHoverAnim, body re-port onto the shared headers (PRIORITY beh71 rest, D-DEF65-1)

HAND_TABLE_CHANGES is empty. One header opt-in (HEADERS/engine/CAnimSet.h). No test change, no self respell. 1 row, ACCEPT.
Stacks on nothing unlanded: the hover header is main HEAD's (hover7's FABLE_RETAIL_CMODEHOVERBASE_HOVERANIM is in it).
**One NF532-4 finding, with identity proof** (below): the gained pick-any `??0CAnimInit@@QAE@EKJW4EAnimUpdateMode@@_NKJ@Z` reads NEQ at 0x005B33F4.

| row | self (unchanged) | strict |
|---|---|---|
| 0x008EA9F0 | `?UpdateHoverAnim@CModeHoverBase@NCreatureMode@@AAEXXZ` | HEADER_POLICY (HEAD) -> RELOCATION_MATCH PASS |

The row matched on its first compile (189 instructions, same as retail). The row-local CCharString / CAnimInit / CAnimateThing / CTCAnimationComplex /
CAnimationEntry / CTCDriverBase / CThingCreatureBase / CCountedPointer (with a hand-written `CCountedPointer<const T>` specialisation) / CModeBase /
CModeHoverBase / CAnimQueue models are gone. What the row is now:
- `ParentThing.GetTC(TCI_ANIMATION, &animComplex)` (FABLE_RETAIL_CTHING_GETTC_EXPANDED, the form of landed OnActivate 0x008EACB0).
- `animation.PeekMainAnim().IsLooping()` and `.IsFinished()`: FableWin `?PeekMainAnim@CAnimateThing@@QBEABVCAnimSet@@XZ` (header, FABLE_RETAIL_CANIMATETHING_MAINANIM),
  `?IsFinished@CAnimSet@@QBE_NXZ` (header inline body, FABLE_RETAIL_CANIMSET_TYPE + _STRAFE_ACCESSORS_PASS24) and the new `?IsLooping@CAnimSet@@QBE_NXZ`.
  DEF66's notes proposed IsMainAnimLooping / an inline IsMainAnimFinished in engine/CAnimateThing.h; they are not needed (same bytes through PeekMainAnim), so
  CAnimateThing.h is untouched. Which of the two source spellings retail used is not decidable from the bytes (inference).
- The by-value C3DVector from `[creature+0x60]` slot 70 (+0x118) is `creature.GetPhysicsTC()->GetFacingVector()`: +0x60 is CThing::PhysicsTC (CThing.h asserts it) and
  slot 70 is CTCPhysicsBase::GetFacingVector() (engine/CTCPhysicsBase.h; the landed 0x00862EC0 reads it the same way). The old local model called it
  `CTCDriverBase::GetForward` (CTCDriverBase is +0x5C): a wrong label, never a table line.
- The queued pointer is `CCountedPointer<const CHoverAnim> hoverAnim = AnimQueue.front();` through the header's converting constructor. The destructor question
  DEF66 raised answers itself: with the header's default destructor body VC7.1 expands the const instance and calls the non-const one at 0x0073D630, as retail.
- `AnimQueue.pop_front()` / `push_back` on std::list (FABLE_RETAIL_STLP_LIST, _ERASE_NOINLINE, _PUSHBACK_NOINLINE); `CCountedPointer<CHoverAnim>(new CHoverAnim(entry, name, true))`
  with FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR (0x008EBE90).

## Header (add-only, default off)
engine/CAnimSet.h: `FABLE_RETAIL_CANIMSET_ISLOOPING` adds `bool IsLooping()const{return Looping;}` (FableWin.pdb 0x01E9BEC0 `?IsLooping@CAnimSet@@QBE_NXZ`: **one PDB**, used as
proven and noted; second source: the retail bytes `test byte [set+51h],1` at 0x008EAA66 / 0x008EAB74 = the Ego_r layout's Looping bit). logs/ppid.txt: all 177 landed
includers of CAnimSet.h (transitively) preprocess identically; control 008ea9f0 DIFF.

## Tables
- TABLE_CHANGES: 2 deletes + 2 adds (witness 008ea9f0). reloc_bindings lines deleted:
  - `?erase@CAnimQueue@CModeHoverBase@NCreatureMode@@QAE?AUiterator@123@U4123@@Z` 008ebf30 008ea9f0
  - `?push_back@CAnimQueue@CModeHoverBase@NCreatureMode@@QAEXABV?$CCountedPointer@VCHoverAnim@CModeHoverBase@NCreatureMode@@@@@Z` 008ebf90 008ea9f0
  Added: the STLport self spellings of 0x008EBF30 (list erase) and 0x008EBF90 (list push_back) at the same (target, witness); main had no line for either pair.
- SELF_SYMBOLS / relabel / T3_PULL / CATALOG_CHANGES: none (no T3_PORT_QUEUE line names 0x008EA9F0).

## NF532-4 finding and identity proof
`??0CAnimInit@@QAE@EKJW4EAnimUpdateMode@@_NKJ@Z`: the row's /O2 inline copy (FABLE_RETAIL_CANIMINIT_CTORS) v the size-optimised owner 0x005B33F4 (NEQ 59 v 49). HEAD's row
had a row-local CAnimInit with another constructor signature, so the copy is gained. evidence/SYMEQ.txt: the copy is identical (sha d31c11b6c493, 24 instructions) to the
one the landed object of OnActivate 0x008EACB0 carries (F-DEF65-8 there). No other NEQ (9 EQ, 34 NOADDR).

## Gates (evidence/)
- Grades non-strict: HEAD, new, after tables RELOCATION_MATCH PASS. Strict: HEADER_POLICY at HEAD -> RELOCATION_MATCH PASS new and after.
- relsym 0 problems at HEAD, new, after. pk_all (worktree tables; main tables + run): 9 EQ, 1 NEQ (above), 34 NOADDR. Post simulation: 1 hold = that NF532-4 line.
- ppcheck 1 same. purity genuine / genuine. passchk 0 bad. vtgate2 / vtmi OK. land_check pre: screen OK, stops at the claim check; lcrest PASS.
- Witness: 5 table lines reproduced, 0 rows with a missing pair. The one other-spelling pair is `?GetAnimation@CTCAnimationComplex@@QAEAAVCAnimateThing@@XZ` at 0x0070B460
  against the stand-in self `?DrawGetEnvironment@@YIHPBE@Z` there (queue line land1123nf314; the pair is bound in main through other witnesses, relsym 0 problems; F-DEF65-8 reports the same pair for 0x008EACB0; not touched).
- Tracker against main (fresh before): 008ebf30, 008ebf90 split_unknown -> agree_std (EXPECTED_MOVES.tsv).
