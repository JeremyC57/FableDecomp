// std::vector<long>::operator[](size_type) const -- *(begin() + n)
// Leaf: ??A?$vector@JV?$allocator@J@std@@@std@@QBEABJI@Z
// Name: FableWin.pdb (one PDB), STLport 4.6 spelling. Retail: Fable.exe @ 0x0040F220; byte-identical to 0x0040F110, so the instance comes
//   from the callers: every retail call into this address lies in NUISystem::CManager::Action 0x0041E6D3 (3 call sites), whose census binds this exact spelling.
// Shape: the shared STLport header, explicitly instantiated (no local model). Was the made-up ?CSmallVector_operator_index@@YIPAPAVCANavQuadTreeNode@@PAUCSmallVector_Nav@@PAXH@Z (shared with 0x0040F110).
#include "stlport/fable_containers.h"
template const long& std::vector<long>::operator[](size_t) const;
