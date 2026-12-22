# SPLINEPOS_CTOR: CPSCSplineBase::CSplinePosParamData constructor

## Names
- 00b21a00 ??0CSplinePosParamData@CPSCSplineBase@NParticleEngine@@QAE@ABVCCardinalSpline@@@Z. Sources: Ego_r and FableWin, the reference form. The two landed callers bind a pointer form (PAV).

## Rows to edit (3; symbols and opt-ins: rows.tsv)
- 00b21a00 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SPLINEPOS_CTOR/src/00b21a00.cpp): nest the class (NParticleEngine::CPSCSplineBase) and take the spline by const reference; new self.
- 00b22310 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SPLINEPOS_CTOR/src/00b22310.cpp): declare the reference form and pass Spline.
- 00b22530 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SPLINEPOS_CTOR/src/00b22530.cpp): the same.

## Settled: do not decide again
- A reference and a pointer argument are the same word; the store and the reload through the member stay.
- The two callers also declare CSplineRandomOffsetData(CCardinalSpline*) 0x00B21DD0: another name, not touched here.

## Read or inferred
- Read: PDB names, all three sources.
- Inferred: nothing.

STATUS: READY
