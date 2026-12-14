// std::list<T_005b2847>::~list() -- STLport list destructor: clear the nodes (out-of-line _List_base::clear @ 0x005B21A1) then free the sentinel node
// Renamed (fistp pass, 2026-10-24) from CFileInstaller::CActiveFile::OnReadFinished @ 00/5b/CActiveFile_OnReadFinished_005b2847.cpp: 23/25-byte STLport list destructor: `mov esi,ecx ; call clear (0x005B21A1) ; if (sentinel) free(sentinel)`; the node type T is not recoverable from the bytes (the label CFileInstaller::CActiveFile::OnReadFinished was propagated across 165 byte-twins); descriptive placeholder (size-optimised TU: pop ecx)
// Retail: Fable.exe (TLC, VC7.1) @ 0x005B2847, 23 bytes.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/005b2847 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??1?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@4@@std@@QAE@XZ
// Flags: /O2 /Os /Oy /W3
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
#include "stlport/fable_map.h"

namespace NUISystem { class CComponent; class CList; }
namespace std {
typedef NUISystem::CComponent* MenuEntry;
typedef pair<MenuEntry const,pair<CWideString, long> > TradeEntry;
typedef _Rb_tree<MenuEntry, TradeEntry, _Select1st<TradeEntry>,
                 less<MenuEntry>, allocator<TradeEntry> > TradeTree;
template TradeTree::~_Rb_tree();
}
