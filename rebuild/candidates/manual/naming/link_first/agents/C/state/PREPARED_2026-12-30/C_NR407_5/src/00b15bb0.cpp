// CArray<C3DVector>::operator=(const CArray<C3DVector>& other) -- assigns the points with operator= of std::vector<C3DVector>
// Leaf: ??4?$CArray@VC3DVector@@@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B15BB0, 19 bytes, `ret 4`; nothing in Fable.exe refers to it.
// Callee: std::vector<C3DVector>::operator= 0x0075B8D0.
// TU: Option S thin row of 0x00B149D0 (NParticleEngine::CPSCEmitterGeneric::ReadBinary), whose object writes this copy; no code of its own here.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA   // the unused copy of CCountedPointer<CCardinalSpline>::ReleaseData is the function at 0x0075F060
#include "../src/compiled/00/b1/NParticleEngineCPSCEmitterGeneric_ReadBinary_00b149d0.cpp"
