# 0x00D886B0 CQ_HeroSoulsNostroScript::CGuardNearGraveyardPath::Main -- next-session LANDING CANDIDATE (coordinator correction 2026-12-08)

**Correction (advisor 2026-12-08, owner delegated).** R1 (2026-11-27) grants an in-class Main; it does not require one. Landed script
Main rows are 680 out of class and 17 in class (source scan, 2026-12-08). So b0, an out-of-class Main with `/d2inlT30`, is an ordinary
preference-2 flag row, not an object-mode hold.

**Before landing:**
- the class from the shared header engine/CQ_HeroSoulsNostroScript.h, through an add-only opt-in in place of b0's row-local re-declaration;
- the smallest working T value (measured);
- `// Flags:` and `// Inline-budget:` lines;
- a self-contained test;
- strict vland;
- pick-any with both checkers.

The text below is the run-17 hold, kept for its evidence.

# 0x00D886B0 CQ_HeroSoulsNostroScript::CGuardNearGraveyardPath::Main -- HELD (B12A run 17): compile-order residue; coordinator decision

## The match that exists, and why it is not landable as is
- v/b0.cpp (= differ draft: OUT-OF-CLASS Main, row-local re-declaration of CQ_HeroSoulsNostroScript + nested class) with
  `--flags /d2inlT30` grades RELOCATION_MATCH (fg, run 17; ATTEMPTS.log 20:24). Trace binl/b0_d2inlT30: MovieBase ctor +,- and
  ~MovieBase one expanded / five called = retail's per-site pattern, all decisions on the HEURISTIC (H) path.
- FableWin.pdb (llvm-pdbutil, module 11 register_scripts.obj): this Main's S_FRAMEPROC says `marked inline` (as CAssassin2::Main,
  the R1 reference, does). So R1 (EXTRA_RULES 2026-11-27) applies: Main in class, in engine/CQ_HeroSoulsNostroScript.h behind an
  add-only opt-in; a row-local definition/`inline` is declined. b0's out-of-class non-inline Main and its local class model both
  contradict that evidence.
## The evidence form does not match in a one-row TU
- In-class route (v/c1.cpp, overlay hdr/engine/CQ_HeroSoulsNostroScript.h opt-in FABLE_RETAIL_CQ_HEROSOULSNOSTROSCRIPT_GUARDNEARGRAVEYARDPATH):
  every movie / ScriptThing decision is on the BUDGET (B) path; default 2176v2064; traced /d2inlT20..80 (run 15) and /d2inlS10/15/20/30
  (run 17): all movie sites stay expanded. No flag moves it.
- Retail = the H-path pattern (reproduced exactly by H + T30). In retail's register_scripts.obj the in-class Main is compiled lazily,
  after other functions have compiled its callees (H); in a one-row TU the in-class Main sees them uncompiled (B). That is the
  compile-order family of 0x00DDD430 -> EXTRA_RULES 2026-11-24: wait for object mode (expected: in-class + /d2inlT30 there).
## Coordinator options
(a) object mode (in-class R1 form + /d2inlT30, Inline-budget line); (b) an owner ruling accepting the out-of-class form (b0 would
still need porting onto the shared header with a declaration-only nested class opt-in, then strict vland / test / pick-any).
Grades this run: 2 (b0 /d2inlT30 RELOCATION_MATCH, graded first with the wrong public leaf ...UAEXXZ, regraded with the correct private leaf ?Main@CGuardNearGraveyardPath@CQ_HeroSoulsNostroScript@NScript@@EAEXXZ: RELOCATION_MATCH). fg-only: no strict vland, local class model, no test, no pick-any. No new scaffolding added.
- run17 trace c3oo (overlay hx3: Main declared in class, defined `inline` out of class in the header): still all-B (? B B B ? B B B). NARROWED: what is shown is that THIS Main, emitted through the in-class ctor/Alloc (vtable) path in a one-row TU, takes the B path. It is NOT shown that any inline Main is B: the 0x00E19560 diagnostic v/t_inline.cpp (inline body) traced all-H. Also c1 (in-class) and b0 (out-of-class) are not the same body text, so c1-vs-b0 is not a pure placement A/B.
- Negative control (FableWin module 11): register_scripts.obj's own LoadDataFromMarker S_FRAMEPROC = `has eh` without `marked inline`; this Main = `has eh | marked inline`. The flag discriminates.
