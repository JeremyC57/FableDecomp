// std::_Rb_tree::~_Rb_tree() -- STLport 4.6 tree destructor: when the tree holds nodes _M_erase 0x006F4C20 on the root, header reset, count zeroed;
//   then the header node freed
// Leaf: ??1?$_Rb_tree@_KU?$pair@$$CB_KUCCombatantInfo@@@std@@U?$_Select1st@U?$pair@$$CB_KUCCombatantInfo@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KUCCombatantInfo@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F4DF0, 66 bytes; unreferenced (no call, jump or address in Fable.exe).
// Type: std::_Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, CCombatantInfo>, std::_Select1st<std::pair<unsigned __int64 const,
//   CCombatantInfo> >, std::less<unsigned __int64>, std::allocator<std::pair<unsigned __int64 const, CCombatantInfo> > >, the type of the landed
//   callee 0x006F4C20 (_M_erase).
// Order: of the two bodies over this callee the higher one, 0x006F5040, directly follows the container's constructor 0x006F5000 and is ~map; this one
//   is the tree's (ruling R-B1-2). _Rb_tree instances are in no PDB name set: descriptive_names.tsv.
// Was the stand-in ??1CRetailTree_erase006f4c20@@QAE@XZ, shared with 0x006F5040.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_compiler.h"
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_MAP_COPY_OUTOFLINE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "stlport/fable_map.h"
#include "engine/CCombatantInfo.h"

template std::_Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, CCombatantInfo >, std::_Select1st<std::pair<unsigned __int64 const, CCombatantInfo > >, std::less<unsigned __int64 >, std::allocator<std::pair<unsigned __int64 const, CCombatantInfo > > >::~_Rb_tree();
