// __thiscall std::map<long, class std::map<long, class CCountedPointer<class CEngineSceneMap>, struct std::less<long>, class std::allocator<struct std::pair<long const, class CCountedPointer<class CEngineSceneMap>>>>, struct std::less<long>, class std::allocator<struct std::pair<long const, class std::map<long, class CCountedPointer<class CEngineSceneMap>, struct std::less<long>, class std::allocator<struct std::pair<long const, class CCountedPointer<class CEngineSceneMap>>>>>>>::~map<long, class std::map<long, class CCountedPointer<class CEngineSceneMap>, struct std::less<long>, class std::allocator<struct std::pair<long const, class CCountedPointer<class CEngineSceneMap>>>>, struct std::less<long>, class std::allocator<struct std::pair<long const, class std::map<long, class CCountedPointer<class CEngineSceneMap>, struct std::less<long>, class std::allocator<struct std::pair<long const, class CCountedPointer<class CEngineSceneMap>>>>>>>(void)
// Leaf: ??1?$map@JV?$map@JV?$CCountedPointer@VCEngineSceneMap@@@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@3@@std@@U?$less@J@2@V?$allocator@U?$pair@$$CBJV?$map@JV?$CCountedPointer@VCEngineSceneMap@@@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@3@@std@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B98890
// Name: calls the landed _M_erase of this tree at 00b98350.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x00B98350 + pair order. Was ??1CRetailTree_erase00b98350@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x00B98350 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
class CEngineSceneMap;

template std::map<long, std::map<long, CCountedPointer<CEngineSceneMap >, std::less<long >, std::allocator<std::pair<long const, CCountedPointer<CEngineSceneMap > > > >, std::less<long >, std::allocator<std::pair<long const, std::map<long, CCountedPointer<CEngineSceneMap >, std::less<long >, std::allocator<std::pair<long const, CCountedPointer<CEngineSceneMap > > > > > > >::~map();
