// std::list<std::pair<long, const CNavigatorBase*>>::~list() -- STLport 4.6 list destructor: free every node, reset the header to empty, then free the header node
// Leaf: ??1?$list@U?$pair@JPBVCNavigatorBase@@@std@@V?$allocator@U?$pair@JPBVCNavigatorBase@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A16CB0, thiscall, plain `ret` (the node loop calls free 0x00BFEA14 inline; no element destructor).
// Name (LF3 link-first, 2026-12-19): the landed caller 0x00A175A0 binds this exact spelling here; FableWin.pdb carries it (one PDB set, used as proven;
//   list<T, allocator<T> > mangles alike in Dinkumware and STLport). Was the shared stand-in ?SortTreeRecursively_00436900@@YIXPAUTreeList@@@Z
//   (55 byte-identical list destructors, a strong duplicate).
// Model: explicit instantiation of the shared header's destructor, the landed 0x004B8940 form without the out-of-line clear
//   (FABLE_RETAIL_STLP_LIST_DTOR_IN_LIST: clear + free in ~list).
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_DTOR_IN_LIST
#include "stlport/fable_containers.h"
class CNavigatorBase;
template std::list<std::pair<long, const CNavigatorBase*>, std::allocator<std::pair<long, const CNavigatorBase*> > >::~list();
