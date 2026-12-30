// std::set<CBankFileAsyncData*>::~set() -- the destructor of its tree, expanded
// Leaf: ??1?$set@PAVCBankFileAsyncData@@U?$less@PAVCBankFileAsyncData@@@std@@V?$allocator@PAVCBankFileAsyncData@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D7E50.
// Identity: it calls 0x009D7430, the _M_erase of the two sets of CBankFileAsync (AsyncDataInstances and ReadsToRestart, Ego_r.pdb; name landed there).
// Order: VC7.1 writes a called function before its caller into the object, so of the two equal destructors over one _M_erase the lower address is
//   ~_Rb_tree and the higher one ~set (all landed pairs lie so; the higher one is the one with callers, for instance 0x004AD4A0, 0x007ADD50).
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY                  // 0x009D7430
#define FABLE_RETAIL_SPEECH_SET_DTOR26
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
class CBankFileAsyncData;

template std::set<CBankFileAsyncData* >::~set();
