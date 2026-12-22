// void std::__insertion_sort<CEngineSubPrimitiveRenderer::CSortElement *, std::less<CEngineSubPrimitiveRenderer::CSortElement>>(CEngineSubPrimitiveRenderer::CSortElement *, CEngin... -- STLport insertion sort over CEngineSubPrimitiveRenderer::CSortElement (unsigned sort value, sub-primitive pointer): every element after the first goes through the out-of-line __linear_insert(first, i, *i, comp)
//   Was the stand-in label: std::__insertion_sort(CSortElement* first, CSortElement* last, CSortLess comp) -- STLport insertion sort over CEngineSubPrimitiveRenderer::CSortElement (unsigned sort ...
// Leaf: ??$__insertion_sort@PAVCSortElement@CEngineSubPrimitiveRenderer@@U?$less@VCSortElement@CEngineSubPrimitiveRenderer@@@std@@@std@@YIXPAVCSortElement@CEngineSubPrimitiveRenderer@@0U?$less@VCSortElement@CEngineSubPrimitiveRenderer@@@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B85B30, 54 bytes, `ret 4` (__fastcall: first in ecx, last in edx, the
// 4-byte comparator on the stack -- the SGI/STLport algorithm TUs are /Gr).
// Callee: 0x00B85870 std::__linear_insert(first, last, value, comp) (manifest "Insertion_HeapShift" is propagated; its
// only caller is this body; it compares `value.SortValue < first->SortValue` unsigned, `cmp ; jae`).
// Label: catalogued as `_Insertion_sort1<pair<long,long>*, CKeyPairCompareLess<long,long> >` (propagated over the
// byte-identical 0x00AD5B50); the element is the PDB's 8-byte CEngineSubPrimitiveRenderer::CSortElement { ulong
// SortValue; CEngineSubPrimitiveBase* SubPrimitive; } -- its neighbour 0x00B85510 merges the same elements.
// comparator dword is loaded once into ebp and pushed each iteration. The callee-saved pushes are shrink-wrapped behind
// the two early exits (VC7.1 RTM does this on its own for this loop).
// TU: VC7.1 emits ??$__insertion_sort@PAVCSortElement@CEngineSubPrimitiveRenderer@@U?$less@VCSortElement@CEngineSubPrimitiveRenderer@@@std@@@std@@YIXPAVCSortElement@CEngineSubPrimitiveRenderer@@0U?$less@VCSortElement@CEngineSubPrimitiveRenderer@@@0@@Z as a pick-any COMDAT in the landed row 0x00B85B90 (std_chunkinsertionsort_00b85b90.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/b8/std_chunkinsertionsort_00b85b90.cpp"
