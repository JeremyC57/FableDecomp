// std::_Rb_tree<EIdleStateGroup, pair<const EIdleStateGroup, CAIStateGroupBase*>, ...>::~_Rb_tree() -- STLport 4.6 tree destructor: clear()
//   out of line, then free the header node
// Leaf: ??1?$_Rb_tree@W4EIdleStateGroup@@U?$pair@$$CBW4EIdleStateGroup@@PAVCAIStateGroupBase@@@std@@U?$_Select1st@U?$pair@$$CBW4EIdleStateGroup@@PAVCAIStateGroupBase@@@std@@@3@U?$less@W4EIdleStateGroup@@@3@V?$allocator@U?$pair@$$CBW4EIdleStateGroup@@PAVCAIStateGroupBase@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DD56C, 23 bytes, /Os (`call clear ; mov esi,[esi] ; test esi,esi ; je ; push esi ; call free`).
// Identity (agent DEF58, PRIORITY def59): the tree of CTCIdleScheduler::IdleStates (+0x0C; Ego_r.pdb map<EIdleStateGroup,CAIStateGroupBase*>):
//   the implicit ~CTCIdleScheduler 0x004E3275 calls it on this+0x0C (the map's implicit destructor with the tree's inlined); the ~map
//   stub 0x004DFAC0 tail-jumps to it. Its callee 0x004DBC3A is that tree's clear (node-count test, _M_erase 0x004DA468 on the root,
//   header reset), the 0x00593AC7 shape. Was the made-up self ?OnReadFinished_13@@YIXPAUCActiveFile@@@Z (binding ??1CMember_004dd56c@@QAE@XZ).
// Name: STLport 4.6 _tree.h `~_Rb_tree() { clear(); }` with _Rb_tree_base's destructor inlined; a plain std:: spelling (agree_std, Q57-2).
// Model: stlport/fable_map.h, clear kept out of line as retail does (FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE); explicit instantiation of the
//   destructor. This object's clear COMDAT is retail 0x004DBC3A (a thin row of this file).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#include "stlport/fable_map.h"
enum EIdleStateGroup;
class CAIStateGroupBase;
template std::_Rb_tree<EIdleStateGroup, std::pair<const EIdleStateGroup, CAIStateGroupBase*>,
                       std::_Select1st<std::pair<const EIdleStateGroup, CAIStateGroupBase*> >, std::less<EIdleStateGroup>,
                       std::allocator<std::pair<const EIdleStateGroup, CAIStateGroupBase*> > >::~_Rb_tree();
