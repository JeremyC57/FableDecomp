# 0x00B22F30 NParticleEngine::GFInterpolateArray<unsigned long> -- b1208 run 20 (B12B): RELOCATION_MATCH, 1 grade
What made it match: the old draft (354v340, a local model with a hand-written fistp helper) replaced by the text of the landed
<C3DVector> instance 0x00B15BD0 (= FableWin 0x02F60BC0 statement for statement) with the count from GFInterpolate(long, long, float)
(existing shared FABLE_RETAIL_CPSCATTRACTOR_INTERPOLATE_PASS30 body) and the elements from a new shared unsigned overload
GFInterpolate(unsigned long, unsigned long, float) (FableWin ?GFInterpolate@NParticleEngine@@YIKKKM@Z; new add-only opt-in
FABLE_RETAIL_NPARTICLEENGINE_GFINTERPOLATE_ULONG). First grade RELOCATION_MATCH.
Asm: none in the row; the float-to-long is the shared engine/GFFloatToLongNear.h retail-asm helper (as the landed sibling).
Self-check: vt PASS; vland strict RELOCATION_MATCH PASS, no WARN / RELOC_ lines.
Pick-any: pass26 2/2 EQ (vector copy ctor 0x00535470, vector(n) 0x00A96100 leaf-referenced); pk_all 4/4 bound copies EQ, incl. the
GFInterpolate(long) copy EQ at 0x00B05C20 (confirms the overload); 29 NOADDR. No NEQ copy.
Note: the template GFInterpolateArray is defined in the row (as the landed 0x00B15BD0 does); a later port could move it to the shared
interpolation header for both instances.
