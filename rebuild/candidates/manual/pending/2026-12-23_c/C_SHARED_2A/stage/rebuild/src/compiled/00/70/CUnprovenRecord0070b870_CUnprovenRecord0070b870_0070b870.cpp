// std::_Destroy<CAnimSet>(CAnimSet* p) -- STLport 4.6 _construct.h, `p->~CAnimSet()` expanded: frees the two vectors at +0x10 and +0x04
// Leaf: ??$_Destroy@VCAnimSet@@@std@@YIXPAVCAnimSet@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0070B870, 37 bytes; the pointer comes in ecx.
// Name: STLport's name, in no PDB (they use another STL). Nothing refers to the function. Its place decides: Fable.exe has the functions of the animation
//   lists from 0x0070B800 to 0x0070BA70 in the order in which the compiler puts them out; this one stands behind the deleting destructor of CAnimSet
//   0x0070B830 and before clear of list<CAnimSet> 0x0070B8A0, which destroys each element with it. The same 37 bytes stand once more, ~CAnimSet 0x0070B800.
// Callee: free 0x00BFEA14 (twice).
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_DESTROY_FASTCALL   // _construct.h's _Destroy with the default calling convention of the game's files
#include "engine/CAnimateThing.h"

template void __fastcall std::_Destroy<CAnimSet>(CAnimSet*);
