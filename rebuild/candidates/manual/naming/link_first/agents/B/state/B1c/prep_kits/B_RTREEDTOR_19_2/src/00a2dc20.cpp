// std::_Rb_tree<CCharString, pair<const CCharString, CArray<CMeshDataBank::CLipSyncEntry> >, ...>::_M_erase(_Rb_tree_node* x) -- STLport 4.6 recursive subtree
//   release of the mesh bank's lip-sync map: for each node erase its right subtree, destroy the value (the entry array, then the key string) and free the
//   node, continuing with its left child
// Leaf: ?_M_erase@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@V?$CArray@VCLipSyncEntry@CMeshDataBank@@@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@V?$CArray@VCLipSyncEntry@CMeshDataBank@@@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@V?$CArray@VCLipSyncEntry@CMeshDataBank@@@@@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@V?$CArray@VCLipSyncEntry@CMeshDataBank@@@@@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A2DC20, 112 bytes, thiscall, `ret 4`; recursive (calls itself at 0x00A2DC39).
// Identity: the tree of CMeshDataBank::LipSyncAnimations (Ego_r.pdb `map<CCharString, CArray<CMeshDataBank::CLipSyncEntry> >`,
//   CLipSyncEntry = CCharString PhonemeName +0, ulong AnimationIndex +4: the 8-byte stride of the element destructor loop).
//   Callers: 0x00A2744A (binder 0x00A27350, already bound to this full spelling), the clear 0x00A2DEB0 and the destructors 0x00A2E1B0 / 0x00A2E240.
// Callees: ~CCharString 0x0099EAE0, free 0x00BFEA14.
// Respelt (B1b; kit B_RTREEDTOR_19_2, B1c): the landed self was a two-argument local _Rb_tree<K, V> over a row-local model (`class pair`, V?$pair), not STLport's
//   five-argument _Rb_tree<K, pair<const K, V>, _Select1st, less, allocator> (U?$pair) that binder 0x00A27350 and descriptive_names.tsv already spell;
//   now the explicit instantiation of stlport/fable_map.h's _M_erase on the shared CMeshDataBank / fable_string headers (no row-local class model).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CMESHDATABANK_CTOR
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_INITIALISEENTRY_PASS27
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "engine/CMeshDataBank.h"

template void std::_Rb_tree<CCharString, std::pair<const CCharString, CArray<CMeshDataBank::CLipSyncEntry> >, std::_Select1st<std::pair<const CCharString, CArray<CMeshDataBank::CLipSyncEntry> > >, std::less<CCharString>,
    std::allocator<std::pair<const CCharString, CArray<CMeshDataBank::CLipSyncEntry> > > >::_M_erase(std::_Rb_tree_node<std::pair<const CCharString, CArray<CMeshDataBank::CLipSyncEntry> > >*);
