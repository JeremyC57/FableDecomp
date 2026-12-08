// std::map<EIdleStateGroup, long>::map() -- STLport 4.6 map default constructor: the tree constructor with empty less / allocator
//   temporaries
// Leaf: ??0?$map@W4EIdleStateGroup@@JU?$less@W4EIdleStateGroup@@@std@@V?$allocator@U?$pair@$$CBW4EIdleStateGroup@@J@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DFA89, 25 bytes, thiscall plain `ret`, /Os (frame; both empty temporaries packed into one `[ebp-1]`
//   slot; returns this).
// Identity (agent DEF59, 2026-12-08): callers 0x004E1554 (the CTCIdleScheduler constructor 0x004E1537: IdleStatesWeight +0x18) and
//   0x004E3F32 (the CIdleSchedulerDef constructor 0x004E3F21: Period +0x3C), both map<EIdleStateGroup,long> in Ego_r.pdb. The table already
//   binds this spelling here (witness 0x004E3F21), and the landed 0x004E3F21 object's copy of it is EQ to retail at 0x004DFA89 (pk_all).
//   The ~map stub 0x004DFAA2 follows it; the map<EIdleStateGroup,CAIStateGroupBase*> twin is 0x004DFAA7 (run cb).
// Name: STLport 4.6 _map.h `map() : _M_t(_Compare(), allocator_type()) {}`; FableWin.pdb names map<enum EIdleStateGroup,long,...>::map
//   (S_GPROC32 at symbols offset 848464). Was the made-up ?map@map_T_004dfa89@std@@ (label renamed from the propagated
//   CDisplayManager::CopyBackBufferToTexture).
// Callees: the tree constructor _Rb_tree(const less&, const allocator&) 0x004DD501 (respelt in this run).
// Model: the landed 0x00593ED0 / run cb 0x004DFAA7 form (FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE, FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
enum EIdleStateGroup;
template std::map<EIdleStateGroup, long, std::less<EIdleStateGroup>, std::allocator<std::pair<const EIdleStateGroup, long> > >::map();
