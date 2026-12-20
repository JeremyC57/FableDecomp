// std::_Rb_tree<...>::~_Rb_tree() of the map<NCameraModes::EMode, CCountedPointer<NCameraModes::CBaseInit> > tree -- STLport 4.6 _tree.h destructor: clear() inline (when the tree holds nodes, _M_erase 0x0069D3D0
//   on the root, then the header's left / parent / right reset and the count zeroed), then the inline _Rb_tree_base destructor frees the header node (free 0x00BFEA14)
// Leaf: ??1?$_Rb_tree@W4EMode@NCameraModes@@U?$pair@$$CBW4EMode@NCameraModes@@V?$CCountedPointer@VCBaseInit@NCameraModes@@@@@std@@U?$_Select1st@U?$pair@$$CBW4EMode@NCameraModes@@V?$CCountedPointer@VCBaseInit@NCameraModes@@@@@std@@@4@U?$less@W4EMode@NCameraModes@@@4@V?$allocator@U?$pair@$$CBW4EMode@NCameraModes@@V?$CCountedPointer@VCBaseInit@NCameraModes@@@@@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0069DA60, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF15, ruling R-B1-2): the tree type is the proven callee's: 0x0069D3D0 is STLport _M_erase of map<NCameraModes::EMode, CCountedPointer<NCameraModes::CBaseInit> > (CGameCameraManager::RegisteredModes at +0x150 (Ego_r layout), cleared by the landed ~CGameCameraManager 0x00699BF0, Ego_r.pdb; see that row).
//   Retail holds two bodies over that callee that differ only in their rel32 call displacements (same targets), 0x0069DA60 and 0x0069DB60: the tree's destructor
//   and the container's (which holds the tree as its member _M_t and inlines this whole body). Retail links without identical-COMDAT folding
//   (/DEBUG defaults NOREF,NOICF; B_RTREEDTOR ICF addendum), so both stay.
// Order (R-B1-2 step 2): (a) PDB name sets: no ~_Rb_tree instance name (none in any set); FableWin.pdb holds the container spelling ??1?$map@W4EMode@NCameraModes@@.. (no address of ours); (b) $MAP has no name at either address;
//   (c) retail neighbours (EXTRA_RULES tree-member run, ead02e1e72): this body sits in its own tree's member run: prev 0x0069D900 ?insert_unique@?$_Rb_tree<NCameraModes::EMode, pair<const NCameraModes::EMode, CCountedPointer<CBaseInit> >..> (agree_std, the callee's instantiation), next 0x0069DB20 map::map() (agree_pdb);
//   its twin 0x0069DB60 directly follows map::map() 0x0069DB20 (agree_pdb). Same-body check: no ~multimap over these tree arguments and no class whose
//   only member is this map in the PDB name sets, the census or the Ego_r layouts. Descriptive-by-library (descriptive_names.tsv line).
// Was the stand-in ??1CRetailTree_erase0069d3d0@@QAE@XZ over a local node model, shared with 0x0069DB60 (group-1 collision).
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
#include "engine/NCameraModes_Types.h"
namespace NCameraModes { class CBaseInit; }

template std::_Rb_tree<NCameraModes::EMode, std::pair<NCameraModes::EMode const, CCountedPointer<NCameraModes::CBaseInit> >, std::_Select1st<std::pair<NCameraModes::EMode const, CCountedPointer<NCameraModes::CBaseInit> > >, std::less<NCameraModes::EMode>, std::allocator<std::pair<NCameraModes::EMode const, CCountedPointer<NCameraModes::CBaseInit> > > >::~_Rb_tree();
