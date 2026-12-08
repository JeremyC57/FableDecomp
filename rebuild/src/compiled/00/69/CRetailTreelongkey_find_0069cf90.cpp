// std::map<NCameraModes::EMode, CCountedPointer<NCameraModes::CBaseInit> >'s tree find (STLport 4.6.1 _tree.h member-template find<_KT>, non-const) -- lower-bound walk, end() unless the key matches
// Retail: Fable.exe (TLC, VC7.1) @ 0x0069CF90, 71 bytes, `ret 8` (hidden iterator result + key reference); keys compare signed (`jl` / `jge`).
// Types (NFB16 longfind, 2026-12-08; F-NFB15-2): (1) the receiver is CGameCameraManager::RegisteredModes (Ego_r.pdb +0x150, FableWin.pdb +0x17C; retail +0x138, engine/CGameCameraManager.h);
//   (2) retail caller(s): CGameCameraManager::PreparePendingMode 0x00698840 and PushSpecialCameraMode 0x00698F50 [QAE] (`lea ecx,[esi+138h]`);
//   (3) exclusion: retail keeps every byte-identical copy of this body (no ICF), so this address is one instantiation; the spelling
//   is unique in self_symbols / Leaf lines / reloc_bindings. Neither PDB lists the inline member template, so the spelling is the repo's
//   STLport form (owner D1 2026-11-03; EXTRA_RULES 2026-11-20), read from what VC7.1 emits for this instantiation.
// Was the made-up ?find@CRetailTree_longkey@@QAE?AUiterator@1@ABJ@Z (a row-local tree model; no Leaf line). The body is unchanged.
// Model: the shared stlport/fable_map.h tree with the non-const member-template find (_M_find inlined); the explicit instantiation emits it
//   as its own COMDAT, as q592's 0x00616580.
// Leaf: ??$find@W4EMode@NCameraModes@@@?$_Rb_tree@W4EMode@NCameraModes@@U?$pair@$$CBW4EMode@NCameraModes@@V?$CCountedPointer@VCBaseInit@NCameraModes@@@@@std@@U?$_Select1st@U?$pair@$$CBW4EMode@NCameraModes@@V?$CCountedPointer@VCBaseInit@NCameraModes@@@@@std@@@4@U?$less@W4EMode@NCameraModes@@@4@V?$allocator@U?$pair@$$CBW4EMode@NCameraModes@@V?$CCountedPointer@VCBaseInit@NCameraModes@@@@@std@@@4@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4EMode@NCameraModes@@V?$CCountedPointer@VCBaseInit@NCameraModes@@@@@std@@U?$_Nonconst_traits@U?$pair@$$CBW4EMode@NCameraModes@@V?$CCountedPointer@VCBaseInit@NCameraModes@@@@@std@@@2@@1@ABW4EMode@NCameraModes@@@Z
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
namespace NCameraModes { class CBaseInit; enum EMode; }

typedef std::_Rb_tree<NCameraModes::EMode, std::pair<const NCameraModes::EMode, CCountedPointer<NCameraModes::CBaseInit> >, std::_Select1st<std::pair<const NCameraModes::EMode, CCountedPointer<NCameraModes::CBaseInit> > >, std::less<NCameraModes::EMode>, std::allocator<std::pair<const NCameraModes::EMode, CCountedPointer<NCameraModes::CBaseInit> > > > CTree_0069cf90;
template CTree_0069cf90::iterator CTree_0069cf90::find<NCameraModes::EMode>(const NCameraModes::EMode&);
