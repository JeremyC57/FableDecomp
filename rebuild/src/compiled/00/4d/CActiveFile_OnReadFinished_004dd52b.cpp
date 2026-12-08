// std::_Rb_tree<EIdleStateGroup, pair<const EIdleStateGroup, long>, ...>::~_Rb_tree() -- STLport 4.6 tree destructor: clear() out of line,
//   then free the header node
// Leaf: ??1?$_Rb_tree@W4EIdleStateGroup@@U?$pair@$$CBW4EIdleStateGroup@@J@std@@U?$_Select1st@U?$pair@$$CBW4EIdleStateGroup@@J@std@@@3@U?$less@W4EIdleStateGroup@@@3@V?$allocator@U?$pair@$$CBW4EIdleStateGroup@@J@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DD52B, 23 bytes, /Os (the 0x004DD56C shape).
// Identity (agent DEF58, PRIORITY def59): the tree of CTCIdleScheduler::IdleStatesWeight (+0x18; Ego_r.pdb map<EIdleStateGroup,long>), called
//   by the implicit ~CTCIdleScheduler 0x004E3275 on this+0x18, and of CIdleSchedulerDef::Period (+0x3C; Ego_r.pdb map<EIdleStateGroup,long>),
//   called by that def's scalar deleting destructor 0x004E3F3F; the ~map stub 0x004DFAA2 tail-jumps to it. Its clear 0x004DBBED is already
//   bound with this tree's spelling (witness 0x004E62CA). Was the made-up self @OnReadFinished_12@4 (bindings ??1CMember_004dd52b@@QAE@XZ,
//   ?DestructMember_004dd52b@@YIXPAX@Z).
// Name: STLport 4.6 _tree.h `~_Rb_tree() { clear(); }`; a plain std:: spelling (agree_std, Q57-2).
// Model: as 0x004DD56C (FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE, explicit instantiation). This object's clear COMDAT is retail 0x004DBBED
//   (a thin row of this file).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#include "stlport/fable_map.h"
enum EIdleStateGroup;
template std::_Rb_tree<EIdleStateGroup, std::pair<const EIdleStateGroup, long>,
                       std::_Select1st<std::pair<const EIdleStateGroup, long> >, std::less<EIdleStateGroup>,
                       std::allocator<std::pair<const EIdleStateGroup, long> > >::~_Rb_tree();
