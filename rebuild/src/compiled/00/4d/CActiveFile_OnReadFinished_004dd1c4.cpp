//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   helper at 0x4db806, __fastcall(this) -> void  (single ptr arg -> ecx only)
//   operator delete at 0xbfea14, cdecl(void*)
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/005ac10e/respell/004dd1c4 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Native map from inventory UI components to item quantities.
// Leaf: ??1?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@J@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@J@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@J@std@@@4@@std@@QAE@XZ
// Flags: /O2 /Os /Oy /W3
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
namespace NUISystem {class CComponent;}
namespace std {
typedef NUISystem::CComponent* Key;
typedef pair<Key const,long> Entry;
typedef _Rb_tree<Key,Entry,_Select1st<Entry>,less<Key>,allocator<Entry> > Tree;
template Tree::~_Rb_tree();
}
