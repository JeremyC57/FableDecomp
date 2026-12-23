// __thiscall std::map<enum EActionRegisteredType, class CCountedPointer<class CCreatureActionBase>, struct std::less<enum EActionRegisteredType>, class std::allocator<struct std::pair<enum EActionRegisteredType const, class CCountedPointer<class CCreatureActionBase>>>>::~map<enum EActionRegisteredType, class CCountedPointer<class CCreatureActionBase>, struct std::less<enum EActionRegisteredType>, class std::allocator<struct std::pair<enum EActionRegisteredType const, class CCountedPointer<class CCreatureActionBase>>>>(void)
// Leaf: ??1?$map@W4EActionRegisteredType@@V?$CCountedPointer@VCCreatureActionBase@@@@U?$less@W4EActionRegisteredType@@@std@@V?$allocator@U?$pair@$$CBW4EActionRegisteredType@@V?$CCountedPointer@VCCreatureActionBase@@@@@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00696EB0
// Name: calls the landed _M_erase of this tree at 00696970.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x00696970 + pair order. Was ??1CRetailTree_erase00696970@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x00696970 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#include "fable_compiler.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCountedPointer.h"
#include "engine/EActionRegisteredType.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"

template std::map<EActionRegisteredType, CCountedPointer<CCreatureActionBase >, std::less<EActionRegisteredType >, std::allocator<std::pair<EActionRegisteredType const, CCountedPointer<CCreatureActionBase > > > >::~map();
