// std::fill<QuadricOptimiserInternals::CUniqueVertex*, CUniqueVertex>(first, last, value) -- STLport 4.6 _algobase.h fill as retail's __fastcall instance
// Leaf: ??$fill@PAVCUniqueVertex@QuadricOptimiserInternals@@V12@@std@@YIXPAVCUniqueVertex@QuadricOptimiserInternals@@0ABV12@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AD6B50, 73 bytes, `__fastcall` (first ecx, last edx, value pointer
//   on the stack), `ret 4`; `last` is spilled to the frame (`push ecx` slot) for the loop test.
// Identity: 28-byte stride = {bool +0, 12-byte member +4, 12-byte member +0x10}, both members assigned through
//   0x00AD3720, an STLport _Rb_tree operator= (clear through the set<unsigned long> _M_erase 0x004CF810, then
//   _M_copy 0x00AD3230): Ego_r.pdb QuadricOptimiserInternals::CUniqueVertex {bool Exists; CIndexList VertexIndices;
//   CIndexList FaceList}, CIndexList = {set<unsigned long> Indices}. Its fill-insert caller 0x00AD7E80 is also called
//   from the COptimisedPrimitive constructor 0x00ACDB80 (UniqueVertices). The manifest's "pair<CCharString,
//   CCharString>" is propagated. One caller, 0x00AD7F86.
// Callees: _Rb_tree<unsigned long, ...>::operator= @ 0x00AD3720 (twice).
// Shape: STLport fill with CUniqueVertex's implicit operator= inline (the bool, then the two CIndexList implicit
//   operator= -> set::operator= inline -> the tree's operator= out of line); both member addresses of val hoisted.
// Header port (NFB13 run rbt, F-NFB12-4 / F-NFB11-5): the row-local _Rb_tree / set / CUniqueVertex models replaced by engine/QuadricOptimiserTypes.h
//   (FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX: Ego_r.pdb CUniqueVertex / CIndexList over stlport/fable_map.h) and STLport's own fill
//   (FABLE_RETAIL_STLP_FILL_FASTCALL); the tree assignment now binds 0x00AD3720 by its self spelling.
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#define FABLE_RETAIL_STLP_FILL_FASTCALL
#include "engine/QuadricOptimiserTypes.h"

using QuadricOptimiserInternals::CUniqueVertex;

template void FABLE_FASTCALL std::fill<CUniqueVertex*, CUniqueVertex>(CUniqueVertex*, CUniqueVertex*, const CUniqueVertex&);
