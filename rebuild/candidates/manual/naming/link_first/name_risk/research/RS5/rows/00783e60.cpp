// __thiscall std::_Rb_tree<unsigned __int64, struct std::pair<unsigned __int64 const, class CIntelligentPointer<class CThing>>, struct std::_Select1st<struct std::pair<unsigned __int64 const, class CIntelligentPointer<class CThing>>>, struct std::less<unsigned __int64>, class std::allocator<struct std::pair<unsigned __int64 const, class CIntelligentPointer<class CThing>>>>::~_Rb_tree<unsigned __int64, struct std::pair<unsigned __int64 const, class CIntelligentPointer<class CThing>>, struct std::_Select1st<struct std::pair<unsigned __int64 const, class CIntelligentPointer<class CThing>>>, struct std::less<unsigned __int64>, class std::allocator<struct std::pair<unsigned __int64 const, class CIntelligentPointer<class CThing>>>>(void)
// Leaf: ??1?$_Rb_tree@_KU?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@U?$_Select1st@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00783E60
// Name: CTCBoastingCrowdControl ctor/Shutdown call it; Ego_r member HeroCrowdThings (+16).
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x00782FE0 + pair order. Was ??1CRetailTree_erase00782fe0@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x00782FE0 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_compiler.h"
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#include "stlport/fable_map.h"
#include "engine/CIntelligentPointer.h"
class CThing;

template std::_Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, CIntelligentPointer<CThing > >, std::_Select1st<std::pair<unsigned __int64 const, CIntelligentPointer<CThing > > >, std::less<unsigned __int64 >, std::allocator<std::pair<unsigned __int64 const, CIntelligentPointer<CThing > > > >::~_Rb_tree();
