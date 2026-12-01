# NF568 landing (2026-12-01): U1 (F567-4 PlayAnimation ctor unit, 26 rows), C3 (sky unit, 2 rows), C2 (0x00659EA9); C4 held

Hand-back: `pending/2026-12-01_nf568_handback/`. agree_pdb 32,664 -> 32,676 (12 expected moves, exactly; agree_std 5,342).
Run dirs: this one, `2026-12-01_landing_nf568_c3`, `2026-12-01_landing_nf568_c2`.

## Units
- **U1:** 0x008424F0's self PAV -> AAV (`??0CCreatureAction_PlayAnimation@@QAE@AAVCThingCreatureBase@@...`, Ego_r + FableWin); its 25 PAV /
  PAVCThing binders pass `*creature` (two through `*reinterpret_cast<CThingCreatureBase*>(GetCreature())`, RN568-2 debt). Table: the PAV and
  PAVCThing lines deleted (no landed object emits either; re-censused at HEAD). 8 kept stand-in callee pairs are HEAD debt (RN568-1, DEBT.tsv).
- **C3:** 0x00B66190 (RenderSky) and 0x00B63010 (RenderBaseBand) move onto engine CEngineSkyRenderer's retail private members; five
  `_Methods` table lines deleted (the targets' selves are the PDB spellings). 0x00B662F0's PBV RenderSky stand-in stays (F568-12).
- **C2:** 0x00659EA9 moves its row-local CTCVillage / CTaskList model onto engine/CTCVillage.h; the six RemoveThingFromTaskList<T> calls bind
  the PDB template spellings; its six `/alternatename` lines are respelled on both sides (RN568-3: accepted). nf312's six lines closed.
- **C4 (0x004175E5) held:** RN568-4 rejected the `this`-cast inside the row-local global's view; HOLDS line.

## Coordinator checks
- U1 callee differential re-read: 49 changed pairs, all PlayAnimation ctor spellings.
- RN568-3 at HEAD: no PDB set, table or self line holds the non-template right-hand spelling; no `drectve unit` T3 line; 0x00660980's landed
  self is the template spelling.
- 0x00B63010 (outside NF568's pool): no open claim, hold or T3 line; only the two C3 rows spell RenderBaseBand.
- land_all: pre x3, lander 26 + 2 + 1 landed / 0 held, multi-target 21 -> 21, tracker exactly 12 moves, pk clean, witness clean. Derived adds:
  C2 / C3's 11 PDB bindings were applied afterwards (seven targets had no self or table line; fix commit, tracker 0 moves); U1's stay
  unapplied (RN568-1 stand-ins, and slot lines whose targets' selves differ).
- T3: 32 lines pulled and restored, 9 closed (`naming/T3_CLOSED_NF568.tsv`).
