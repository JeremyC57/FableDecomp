// __thiscall std::map<unsigned __int64, class CIntelligentPointer<class CThing>, struct std::less<unsigned __int64>, class std::allocator<struct std::pair<unsigned __int64 const, class CIntelligentPointer<class CThing>>>>::~map<unsigned __int64, class CIntelligentPointer<class CThing>, struct std::less<unsigned __int64>, class std::allocator<struct std::pair<unsigned __int64 const, class CIntelligentPointer<class CThing>>>>(void)
// Leaf: ??1?$map@_KV?$CIntelligentPointer@VCThing@@@@U?$less@_K@std@@V?$allocator@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00783FF0
// Name: CTCBoastingCrowdControl ctor/Shutdown call it; Ego_r member HeroCrowdThings (+16).
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x00782FE0 + pair order. Was ??1CRetailTree_erase00782fe0@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x00782FE0 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#include "fable_compiler.h"
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#include "stlport/fable_map.h"
#include "engine/CIntelligentPointer.h"
class CThing;

template std::map<unsigned __int64, CIntelligentPointer<CThing >, std::less<unsigned __int64 >, std::allocator<std::pair<unsigned __int64 const, CIntelligentPointer<CThing > > > >::~map();
