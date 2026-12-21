// std::vector<CCharString>::operator[](size_type) const -- *(begin() + n)
// Leaf: ??A?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QBEABVCCharString@@I@Z
// Name: FableWin.pdb (one PDB), STLport 4.6 spelling. Retail: Fable.exe @ 0x0040F110; byte-identical to 0x0040F220, so the instance comes
//   from the callers: every retail call into this address lies in RunCutsceneMacro 0x00CBFB7D (7 call sites), whose census binds this exact spelling.
// Shape: the shared STLport header, explicitly instantiated (no local model). Was the made-up ?CSmallVector_operator_index@@YIPAPAVCANavQuadTreeNode@@PAUCSmallVector_Nav@@PAXH@Z (shared with 0x0040F220).
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
template const CCharString& std::vector<CCharString>::operator[](size_t) const;
