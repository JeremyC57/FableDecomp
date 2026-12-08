// std::map<EIdleStateGroup, CAIStateGroupBase*>::map() -- STLport 4.6 map default constructor: the tree constructor with empty less /
//   allocator temporaries
// Leaf: ??0?$map@W4EIdleStateGroup@@PAVCAIStateGroupBase@@U?$less@W4EIdleStateGroup@@@std@@V?$allocator@U?$pair@$$CBW4EIdleStateGroup@@PAVCAIStateGroupBase@@@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DFAA7, 25 bytes, thiscall plain `ret`, /Os (frame; both empty temporaries packed into one `[ebp-1]`
//   slot; returns this).
// Identity: the constructor 0x004E1537 builds CTCIdleScheduler::IdleStates (+0x0C; Ego_r.pdb map<EIdleStateGroup,CAIStateGroupBase*>) through
//   it; ported onto engine/CTCIdleScheduler.h in this run, that row calls this spelling. The ~map stub 0x004DFAC0 follows it, as 0x004DFAA2
//   follows the map<EIdleStateGroup,long> constructor 0x004DFA89 (bound ??0?$map@W4EIdleStateGroup@@J...@QAE@XZ, witness 0x004E3F21).
// Name: STLport 4.6 _map.h `map() : _M_t(_Compare(), allocator_type()) {}`; a plain std:: spelling (agree_std, Q57-2). Was the made-up
//   ?map@map_T_004dfaa7@std@@QAEPAU12@XZ; 0x004E1537 bound it as the made-up ??0CIdleStateMap@@QAE@XZ.
// Callees: the tree constructor _Rb_tree(const less&, const allocator&) 0x004DD542 (respelt in this run).
// Model: the landed 0x00593ED0 form: the tree constructor's body visible but kept out of line (FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE),
//   the tree destructor declared only (FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
enum EIdleStateGroup;
class CAIStateGroupBase;
template std::map<EIdleStateGroup, CAIStateGroupBase*, std::less<EIdleStateGroup>, std::allocator<std::pair<const EIdleStateGroup, CAIStateGroupBase*> > >::map();
