//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   __fastcall this=ecx, node=stack. family len45 x5 (template 0042a1b6). self-recursive tree free.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/005ac10e/respell/0042a20a (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Original STLport red-black tree for inventory trade entries.
// Leaf: ?_M_erase@?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@4@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@2@@Z
// Flags: /O2 /Os /Oy /W3
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; class CList; }
namespace std {
typedef NUISystem::CComponent* Key;
typedef pair<Key const,NUISystem::CComponent* > Entry;
typedef _Rb_tree<Key,Entry,_Select1st<Entry>,less<Key>,allocator<Entry> > Tree;
template void Tree::_M_erase(_Rb_tree_node<Entry>*);
}
