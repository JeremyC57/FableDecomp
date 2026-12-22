// std map<long, CCountedPointer<CTexture>> tree -- STLport 4.6 _tree.c insert_unique(iterator, const value_type&)
// Leaf: ?insert_unique@?$_Rb_tree@JU?$pair@$$CBJV?$CCountedPointer@VCTexture@@@@@std@@U?$_Select1st@U?$pair@$$CBJV?$CCountedPointer@VCTexture@@@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCTexture@@@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBJV?$CCountedPointer@VCTexture@@@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJV?$CCountedPointer@VCTexture@@@@@std@@@2@@2@U32@ABU?$pair@$$CBJV?$CCountedPointer@VCTexture@@@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00568AD0.
// Identity: the landed row 0x005698A0 calls this address under exactly this spelling (reloc_bindings). STLport spelling, in no PDB name set (the PDB builds use another STL); the element type is proven by the owner class layout.
// Model: the shared stlport/fable_map.h and the element type's shared header; the explicit instantiation emits the member as its own COMDAT.
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_TREE_DEC_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_INC_OUTOFLINE
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_MEMBERS
#include "engine/CTCHeroOnlineScoreboard.h"
template std::_Rb_tree_iterator<std::pair<long const, CCountedPointer<CTexture> >, std::_Nonconst_traits<std::pair<long const, CCountedPointer<CTexture> > > > std::_Rb_tree<long, std::pair<long const, CCountedPointer<CTexture> >, std::_Select1st<std::pair<long const, CCountedPointer<CTexture> > >, std::less<long >, std::allocator<std::pair<long const, CCountedPointer<CTexture> > > >::insert_unique(std::_Rb_tree_iterator<std::pair<long const, CCountedPointer<CTexture> >, std::_Nonconst_traits<std::pair<long const, CCountedPointer<CTexture> > > >, const std::pair<long const, CCountedPointer<CTexture> >&);
