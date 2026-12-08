// std::set<NUISystem::EEvent>'s tree find (STLport 4.6.1 _tree.h member-template find<_KT>, const) -- lower-bound walk, end() unless the key matches
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052DF20, 71 bytes, `ret 8` (hidden iterator result + key reference); keys compare signed (`jl` / `jge`).
// Types (NFB16 longfind, 2026-12-08; F-NFB15-2): (1) the receiver is NUISystem::CObserver::EventsToObserve (+0x4 in Ego_r.pdb and FableWin.pdb);
//   (2) retail caller(s): NUISystem::CObserver::ObserveEvent 0x0052DA20 (`lea esi,[edi+4]`);
//   (3) exclusion: retail keeps every byte-identical copy of this body (no ICF), so this address is one instantiation; the spelling
//   is unique in self_symbols / Leaf lines / reloc_bindings. Neither PDB lists the inline member template, so the spelling is the repo's
//   STLport form (owner D1 2026-11-03; EXTRA_RULES 2026-11-20), read from what VC7.1 emits for this instantiation.
// Was the made-up ?find@CRetailTree_longkey@@QAE?AUiterator@1@ABJ@Z (a row-local tree model; no Leaf line). The body is unchanged.
// Model: the shared stlport/fable_map.h tree with the const member-template find (_M_find inlined); the explicit instantiation emits it
//   as its own COMDAT, as q592's 0x00616580.
// Leaf: ??$find@W4EEvent@NUISystem@@@?$_Rb_tree@W4EEvent@NUISystem@@W412@U?$_Identity@W4EEvent@NUISystem@@@std@@U?$less@W4EEvent@NUISystem@@@4@V?$allocator@W4EEvent@NUISystem@@@4@@std@@QBE?AU?$_Rb_tree_iterator@W4EEvent@NUISystem@@U?$_Const_traits@W4EEvent@NUISystem@@@std@@@1@ABW4EEvent@NUISystem@@@Z
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY
#include "stlport/fable_map.h"
#include "engine/NUISystem_enums.h"

typedef std::_Rb_tree<NUISystem::EEvent, NUISystem::EEvent, std::_Identity<NUISystem::EEvent>, std::less<NUISystem::EEvent>, std::allocator<NUISystem::EEvent> > CTree_0052df20;
template CTree_0052df20::const_iterator CTree_0052df20::find<NUISystem::EEvent>(const NUISystem::EEvent&) const;
