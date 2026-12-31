// Leaf: ??_G?$pair@$$CBJV?$map@JV?$CCountedPointer@VCEngineSceneMap@@@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@3@@std@@@std@@QAEPAXI@Z
// std::pair<const long, std::map<long, CCountedPointer<CEngineSceneMap> > >'s scalar deleting destructor -- the value of the outer map of the scene:
// its inner map frees the nodes through _M_erase 0x00B97580 and then the header node.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B98230.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY                  // 0x00B97580
#include "engine/CCountedPointer.h"
#include "stlport/fable_map.h"
class CEngineSceneMap;

void operator delete(void* block);                      // 0x00BFE9BC
// Fidelity: scaffolding, not retail: makes the compiler write the pick-any deleting destructor; internal to this TU, never called.
namespace { void DeleteSceneMapEntry(std::pair<const long, std::map<long, CCountedPointer<CEngineSceneMap> > >* entry) { delete entry; } }
