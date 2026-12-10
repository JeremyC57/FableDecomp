# run r3_objfamily (agent FIX1, 2026-12-10): 0x008ED590 CObjectFamilyDef::GetRandomObject DIFFER(141v166) -> RELOCATION_MATCH PASS

**Needs at landing:** row source + test replaced at their existing paths; TABLE_CHANGES 1 delete + 2 adds (witness 008ed590); SELF_SYMBOLS 1
status line (DIFFER -> RELOCATION_MATCH, symbol unchanged). No header change (existing opt-ins: FABLE_RETAIL_REWARD_PICKUP_PASS27 for the class,
FABLE_RETAIL_CMAINGAMECOMPONENT_SAMPLEBANK_WORLDSEED for the inline GetWorldSeed; engine/GFRandom.h inline GFRandom). No relabel, descriptive
line, catalog flag, T3 pull or tracker move. Base: wt_BEH69 = main c9feb40cdc.

## C++ spelling (2 grades)
`if (!Objects.empty()) { sum Objects[i].Probability over i < Objects.size(); long r = GFRandom(total, CMainGameComponent::Get()->GetWorldSeed());
 running sum, return Objects[j].Object when r < running; } return 0;`
Grade 1 had `if (Objects.empty()) return 0;` (an early exit; retail has one exit with all four registers pushed up front): DIFFER(167v166).
The single-exit form matched.

## Tables
- delete `?GFROR13@@YIKK@Z 00497890 008ed590`: the old row's stand-in spelling (unsigned return). This row was its only binder, so the
  symbol leaves the table.
- add `?GFROR13@@YIJK@Z 00497890 008ed590`: the engine/GFRandom.h spelling (Ego_r.pdb ?GFROR13@@YIJK@Z).
- add `?PMainGameComponent@CMainGameComponent@@1PAV1@A 013b86a0 008ed590`: the inline Get(). The HEAD row read the stand-in
  gMainGameComponent with no binding.

## Not clean / inferred
- candidates/object_family_compiled.h: after this run no landed row or test includes it (its only includers were this row's source and
  test). Kept in place; it can be deleted.
- The test builds the def and the main game component from raw buffers (Objects at +0x3C/+0x40, WorldSeed at +0x1613C). It defines the
  protected static PMainGameComponent with a class-scope initialiser, and defines GFROR13.
