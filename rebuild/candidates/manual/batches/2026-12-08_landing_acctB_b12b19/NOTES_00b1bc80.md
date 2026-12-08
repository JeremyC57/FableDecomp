# 0x00B1BC80 NParticleEngine::CPSCDecalRenderer::GetComponentCost -- MATCHED (b1208 run 19, 4 grades)
What made it match (symptom -> source form):
- Old drafts carried a row-local asm FloatToLong: replaced by the shared GFUnpackFloat (engine/GFPackFloat.h, asm only in
  engine/GFFloatToLongNear.h), the FableWin 0x02F55DA0 / Ego_d statement form, std::max (STLport, fable_containers.h).
- 285v280, frame 0x14 v 0x10 (render_size in its own word) -> FABLE_RETAIL_CPARTICLESYSTEM_SCALEPARTICLEDIMENSIONS_FLOAT_INLINE
  (existing opt-in; landed sibling 0x00B05C60 precedent): VC7.1 still calls 0x00AF8F80 but packs render_size with end_render_size.
- Hand-back b1 = FableWin's own text: poly_count = max_decal_count * 2.0 (qword constant at FableWin 0x02F55E2E), poly_cost = 1.0f,
  RenderCost += poly_count * poly_cost + pixel_count (RELOCATION_MATCH; a3 without poly_cost also matched). FableWin max = std::max<float>
  (thunk 0x017970A7 -> ??$max@M@std@@YIABMABM0@Z; retail STLport max inline).
Lessons applied: GOTCHAS GFUnpackFloat in place; sibling GetComponentCost rows of the same psc family; no row asm.
Self-check: vt PASS; vland strict RELOCATION_MATCH PASS, no WARN.
Pick-any (object lv/00/b1/00b1bc80/00b1bc80.obj; pass26 checker + $W/pk.py adapted from b24c pk.py):
- ?ScaleParticleDimensions@CParticleSystem@NParticleEngine@@QBEXAAM@Z EQ 0x00AF8F80 (bound; leaf references it).
- ?GFUnpackFloat@@YIMKKMMK@Z EQ 0x00AF8DC0 (not bound at HEAD; leaf does not reference it, inlined).
- ?GFRoundFloatNear@@YIMMJ@Z EQ 0x005CC530 (not bound at HEAD under this name; leaf does not reference it) -> NAME_FIXES.tsv.
- ?GFFloatToLongNear@@YIJM@Z (15 B), ??$max@M@std@@YAABMABM0@Z (24 B): no retail copy bound; leaf does not reference them.
No NEQ copy. No header overlay.
