# MC2_IP_1: NParticleEngine::CPSCEmitterGeneric::InterpolateTo 0x00B122C0

Gated KIT_MC2_IP_1_GATES_PASS on origin/FullDecomp 218981fa54 (logs/land_check.log). Results:
- regrade 1/1 (strict headers + strict leaf);
- pk_all: EQ 6, NOADDR 39, NEQ 0. The 39 no-home inline copies are listed and unreached; none stops the gate;
- 2 PK_DEBT copies (implicit CArray<C3DVector> copy ctor / operator=), each object-identical to the landed 0x00B22310's own copy;
- 0 LNK2005;
- moves 1, expected 1 (00b122c0 - -> agree_pdb).

## The row
- 0x00B122C0 ?InterpolateTo@CPSCEmitterGeneric@NParticleEngine@@UAEXABVCPSCBase@2@M@Z, 3114 B.
  - RELOCATION_MATCH at default flags, test PASS.
  - FableWin.pdb + Ego_r.pdb. It is the CPSCBase::InterpolateTo slot (ptr 0x012A0064).
- Body, in retail's field order:
  - EmitterType uses GFInterpolateAsFlags.
  - EmitterPosParam uses GFInterpolateUpdateParams; DirectionParamName uses GFInterpolateVectorParams.
  - NonUniformScalingZ uses the unsigned short GFInterpolate.
  - Every other bitfield, the one-bit flags included, uses the unsigned long GFInterpolate.
  - Then the spline's tension and control points, as in the landed sibling CPSCSplineBase::InterpolateTo 0x00B22310.
- Model: the landed CPSCAttractor::InterpolateTo 0x00B17BD0 (GFDebugPDynamicCast, the shared overloads).
- No lever, no Inline-budget line.
- The class is declared through the existing CPSCEMITTERGENERIC_CTOR + _ALLOC opt-ins. No change to CPSCEmitterGeneric.h.
- STLport needs the sibling's recipe plus two existing opt-ins, FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL and FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26.
  - Retail's operator= 0x0075B8D0 calls _M_allocate_and_copy and __uninitialized_copy 0x006EFDB0 out of line.
  - With both opt-ins, the TU's operator= copy is EQ at 276 B, and __uninitialized_copy is EQ.

## Header opt-in (guarded, add-only, no layout change)
- engine/NParticleEngine_ParticleInterpolation.h gets FABLE_RETAIL_NPARTICLEENGINE_GFINTERPOLATEASFLAGS with two helpers:
  - GFInterpolateAsFlags (FableWin/Ego_r ?GFInterpolateAsFlags@NParticleEngine@@YIJJJM@Z): select past 0.5.
  - The unsigned short GFInterpolate (?GFInterpolate@NParticleEngine@@YIGGGM@Z): blend and round.
  - Both bodies are descriptive, read off retail's code.

## Landing
- Queue subject: `land: MC2_IP_1, the generic particle emitter's interpolation gets its body, 1 row (missing-code kit MC2_IP_1)`
- Body: `Adds NParticleEngine::CPSCEmitterGeneric::InterpolateTo 0x00B122C0 (FableWin + Ego_r): every emitter field blended or switched towards the target and the spline's tension and points interpolated, RELOCATION_MATCH with a passing test. One add-only interpolation-header opt-in (GFInterpolateAsFlags, the unsigned short GFInterpolate).`
