// CSmallVector<CThingComponentSet::CEntry, 8>::Clear() -- release the block with delete[] and clear the pointer and the size
// Leaf: ?Clear@?$CSmallVector@VCEntry@CThingComponentSet@@$07@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0044C160, 26 bytes, thiscall; no caller. Callee: operator delete[] 0x00BFEB1C.
// Name: FableWin.pdb has Clear, ~CSmallVector and ~CThingComponentSet of this vector in definition_manager.obj; in Fable.exe three functions with the same 26 bytes stand among
//   the functions of that object: 0x0044C160, 0x0044F6A0 and 0x00450BA0.
//   The bytes are equal, so the choice between the names rests on the order of the functions. In FableWin.exe ~CThingComponentSet calls ~CSmallVector, and that calls Clear. With these bodies VC7.1 writes
//   Clear before ~CSmallVector (five forms compiled: explicit instantiation and plain use). With a destructor that has the body itself it writes ~CSmallVector first.
//   The last of the three is ~CThingComponentSet, known from its caller ~CThingBaseDef 0x00454B4C. So the first is Clear.
// Unit: ~CSmallVector 0x0044F6A0 is a thin row of this file.
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTHINGCOMPONENTSET_ENTRIES
#define FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE
#define FABLE_RETAIL_CSMALLVECTOR_CLEAR_CALLS
#include "fable_string.h"
#include "engine/CThingComponentSet.h"
template void CSmallVector<CThingComponentSet::CEntry, 8>::Clear();
template CSmallVector<CThingComponentSet::CEntry, 8>::~CSmallVector();
