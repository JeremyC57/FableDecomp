// std::_Destroy<CAnimateThing::CDelayedAnimation>(CDelayedAnimation* p) -- STLport 4.6 _construct.h, `p->~CDelayedAnimation()` expanded: clears its list and frees the header node
// Leaf: ??$_Destroy@VCDelayedAnimation@CAnimateThing@@@std@@YIXPAVCDelayedAnimation@CAnimateThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0070B9E0, 25 bytes; the pointer comes in ecx.
// Name: STLport's name, in no PDB (they use another STL). Nothing refers to the function. Its place decides: Fable.exe has the functions of the animation
//   lists from 0x0070B800 to 0x0070BA70 in the order in which the compiler puts them out; this one stands behind the deleting destructor of CDelayedAnimation
//   0x0070B9B0 and before clear of list<CDelayedAnimation> 0x0070BA00, which destroys each element with it. Four functions with this code call 0x0070B8A0:
//   ~_List_base 0x0070B8F0, ~list 0x0070B910, ~CDelayedAnimation 0x0070B990 and this one.
// Callees: clear of list<CAnimSet> 0x0070B8A0, free 0x00BFEA14.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_DESTROY_FASTCALL   // _construct.h's _Destroy with the default calling convention of the game's files
#include "engine/CAnimateThing.h"

template void __fastcall std::_Destroy<CAnimateThing::CDelayedAnimation>(CAnimateThing::CDelayedAnimation*);
