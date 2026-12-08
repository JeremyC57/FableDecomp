// std::map<EIdleStateGroup, long>'s tree find (STLport 4.6.1 _tree.h member-template find<_KT>, const) -- lower-bound walk, end() unless the key matches
// Retail: Fable.exe (TLC, VC7.1) @ 0x008014F0, 71 bytes, `ret 8` (hidden iterator result + key reference); keys compare signed (`jl` / `jge`).
// Types (NFB16 longfind, 2026-12-08; F-NFB15-2): (1) the receiver is CIdleSchedulerDef::Period (Ego_r.pdb +0x40, FableWin.pdb +0x44; retail +0x3C);
//   (2) retail caller(s): CTCIdleScheduler::RegisterIdleStateGroup 0x00801920 and ChooseNewIdle 0x00801A50 (`add ebx,3Ch` on a CDefPointer<const CIdleSchedulerDef>);
//   (3) exclusion: retail keeps every byte-identical copy of this body (no ICF), so this address is one instantiation; the spelling
//   is unique in self_symbols / Leaf lines / reloc_bindings. Neither PDB lists the inline member template, so the spelling is the repo's
//   STLport form (owner D1 2026-11-03; EXTRA_RULES 2026-11-20), read from what VC7.1 emits for this instantiation.
// Was the made-up ?find@CRetailTree_longkey@@QAE?AUiterator@1@ABJ@Z (a row-local tree model; no Leaf line). The body is unchanged.
// Model: the shared stlport/fable_map.h tree with the const member-template find (_M_find inlined); the explicit instantiation emits it
//   as its own COMDAT, as q592's 0x00616580.
// Leaf: ??$find@W4EIdleStateGroup@@@?$_Rb_tree@W4EIdleStateGroup@@U?$pair@$$CBW4EIdleStateGroup@@J@std@@U?$_Select1st@U?$pair@$$CBW4EIdleStateGroup@@J@std@@@3@U?$less@W4EIdleStateGroup@@@3@V?$allocator@U?$pair@$$CBW4EIdleStateGroup@@J@std@@@3@@std@@QBE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4EIdleStateGroup@@J@std@@U?$_Const_traits@U?$pair@$$CBW4EIdleStateGroup@@J@std@@@2@@1@ABW4EIdleStateGroup@@@Z
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY
#include "stlport/fable_map.h"
enum EIdleStateGroup;

typedef std::_Rb_tree<EIdleStateGroup, std::pair<const EIdleStateGroup, long >, std::_Select1st<std::pair<const EIdleStateGroup, long > >, std::less<EIdleStateGroup>, std::allocator<std::pair<const EIdleStateGroup, long > > > CTree_008014f0;
template CTree_008014f0::const_iterator CTree_008014f0::find<EIdleStateGroup>(const EIdleStateGroup&) const;
