// std::list<CCharString>::~list() -- destroy every node, then free the sentinel
// Leaf: ??1?$list@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0075F6C0, 25 bytes.
// Name (LF6 link-first, 2026-12-19): the Ego_r.pdb + FableWin.pdb spelling above; the retail caller 0x00CDDCB0 binds this address under it (link probe
//   wrong binding: it bound the pick-any copy in 0x00CDDCB0). Was a local list stand-in (list_T_0075f6c0) whose destructor called its own clear spelling.
// Form: an explicit instantiation of the shared stlport/fable_containers.h member (route A), pick-any like every other instance.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE   // _List_base::clear is its own row 0x0075F580 (retail calls it)
#include "fable_string.h"
#include "stlport/fable_containers.h"

template std::list<CCharString>::~list();
