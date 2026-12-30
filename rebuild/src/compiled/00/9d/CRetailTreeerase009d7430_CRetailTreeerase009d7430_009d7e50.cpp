// std::set<CBankFileAsyncData*>::~set() -- STLport 4.6 container destructor: the member tree's ~_Rb_tree inline (clear(): _M_erase 0x009D7430 on the root when
//   the tree holds nodes, header reset, count zeroed; then the header node freed, free 0x00BFEA14)
// Leaf: ??1?$set@PAVCBankFileAsyncData@@U?$less@PAVCBankFileAsyncData@@@std@@V?$allocator@PAVCBankFileAsyncData@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009D7E50, 66 bytes.
// Name: FableWin.pdb (one PDB name set); the next function 0x009D7F40 is erase of the same set.
// Form: STLport's set has no user-declared destructor; the header's opt-in declares it and this row supplies the same empty body, explicitly
//   instantiated so VC7.1 emits the out-of-line copy retail keeps (as the landed 0x00825F20).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_SPEECH_SET_DTOR26
#include "stlport/fable_map.h"
class CBankFileAsyncData;

template std::set<CBankFileAsyncData*>::~set();
