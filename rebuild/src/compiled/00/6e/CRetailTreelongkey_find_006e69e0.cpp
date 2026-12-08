// std::map<long, CScriptConversation>'s tree find (STLport 4.6.1 _tree.h member-template find<_KT>, const) -- lower-bound walk, end() unless the key matches
// Retail: Fable.exe (TLC, VC7.1) @ 0x006E69E0, 71 bytes, `ret 8` (hidden iterator result + key reference); keys compare signed (`jl` / `jge`).
// Types (NFB16 longfind, 2026-12-08; F-NFB15-2): (1) the receiver is CScriptConversationManager::Conversations (+0x0 in Ego_r.pdb and FableWin.pdb); its non-const twin find<long> is the landed 0x006E6990;
//   (2) retail caller(s): CScriptConversationManager::IsConversationActive 0x006E5660 [QBE] (the tree is the object itself, `mov esi,ecx`; reached from CGameScriptInterface::IsConversationActive 0x008907D0);
//   (3) exclusion: retail keeps every byte-identical copy of this body (no ICF), so this address is one instantiation; the spelling
//   is unique in self_symbols / Leaf lines / reloc_bindings. Neither PDB lists the inline member template, so the spelling is the repo's
//   STLport form (owner D1 2026-11-03; EXTRA_RULES 2026-11-20), read from what VC7.1 emits for this instantiation.
// Was the made-up ?find@CRetailTree_longkey@@QAE?AUiterator@1@ABJ@Z (a row-local tree model; no Leaf line). The body is unchanged.
// Model: the shared stlport/fable_map.h tree with the const member-template find (_M_find inlined); the explicit instantiation emits it
//   as its own COMDAT, as q592's 0x00616580.
// Leaf: ??$find@J@?$_Rb_tree@JU?$pair@$$CBJVCScriptConversation@@@std@@U?$_Select1st@U?$pair@$$CBJVCScriptConversation@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCScriptConversation@@@std@@@2@@std@@QBE?AU?$_Rb_tree_iterator@U?$pair@$$CBJVCScriptConversation@@@std@@U?$_Const_traits@U?$pair@$$CBJVCScriptConversation@@@std@@@2@@1@ABJ@Z
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY
#include "stlport/fable_map.h"
#include "engine/CScriptConversation.h"

typedef std::_Rb_tree<long, std::pair<const long, CScriptConversation >, std::_Select1st<std::pair<const long, CScriptConversation > >, std::less<long>, std::allocator<std::pair<const long, CScriptConversation > > > CTree_006e69e0;
template CTree_006e69e0::const_iterator CTree_006e69e0::find<long>(const long&) const;
