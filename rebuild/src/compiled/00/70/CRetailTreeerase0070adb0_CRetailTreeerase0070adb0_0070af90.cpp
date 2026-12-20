// std::_Rb_tree<...>::~_Rb_tree() of the map<long, CEngineTextureDecal> tree -- STLport 4.6 _tree.h destructor: clear() inline (when the tree holds nodes, _M_erase 0x0070ADB0
//   on the root, then the header's left / parent / right reset and the count zeroed), then the inline _Rb_tree_base destructor frees the header node (free 0x00BFEA14)
// Leaf: ??1?$_Rb_tree@JU?$pair@$$CBJVCEngineTextureDecal@@@std@@U?$_Select1st@U?$pair@$$CBJVCEngineTextureDecal@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCEngineTextureDecal@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0070AF90, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF15, ruling R-B1-2): the tree type is the proven callee's: 0x0070ADB0 is STLport _M_erase of map<long, CEngineTextureDecal> (the local map<long, CEngineTextureDecal> of the landed CTCTextureDecal::PeekEngineDecals 0x0070A570 (Ego_r CEngineTextureDecal), Ego_r.pdb; see that row).
//   Retail holds two bodies over that callee that differ only in their rel32 call displacements (same targets), 0x0070AF90 and 0x0070B0E0: the tree's destructor
//   and the container's (which holds the tree as its member _M_t and inlines this whole body). Retail links without identical-COMDAT folding
//   (/DEBUG defaults NOREF,NOICF; B_RTREEDTOR ICF addendum), so both stay.
// Order (R-B1-2 step 2): (a) PDB name sets: no ~_Rb_tree instance name (none in any set); FableWin.pdb holds the container spelling ??1?$map@JVCEngineTextureDecal.. (no address of ours); (b) $MAP has no name at either address;
//   (c) retail neighbours (EXTRA_RULES tree-member run, ead02e1e72): this body sits in its own tree's member run: prev 0x0070AEA0
//   ?_M_insert@?$_Rb_tree<long, pair<const long, CEngineTextureDecal>..> (agree_std, the callee's instantiation), next 0x0070AFE0 ?insert_unique of the same
//   instantiation (split_unknown); its twin 0x0070B0E0 directly follows map<long, CEngineTextureDecal>::map() 0x0070B0A0 (agree_pdb). Same-body check:
//   no ~multimap over these tree arguments and no class whose only member is this map in the PDB name sets, the census or the Ego_r layouts.
//   Descriptive-by-library (descriptive_names.tsv line).
// Was the stand-in ??1CRetailTree_erase0070adb0@@QAE@XZ over a local node model, shared with 0x0070B0E0 (group-1 collision).
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/CEngineTextureDecal.h"

template std::_Rb_tree<long, std::pair<long const, CEngineTextureDecal >, std::_Select1st<std::pair<long const, CEngineTextureDecal > >, std::less<long >, std::allocator<std::pair<long const, CEngineTextureDecal > > >::~_Rb_tree();
