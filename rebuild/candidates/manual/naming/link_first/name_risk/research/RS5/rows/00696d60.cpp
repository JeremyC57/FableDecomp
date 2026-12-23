// __thiscall std::_Rb_tree<enum EActionRegisteredType, struct std::pair<enum EActionRegisteredType const, class CCountedPointer<class CCreatureActionBase>>, struct std::_Select1st<struct std::pair<enum EActionRegisteredType const, class CCountedPointer<class CCreatureActionBase>>>, struct std::less<enum EActionRegisteredType>, class std::allocator<struct std::pair<enum EActionRegisteredType const, class CCountedPointer<class CCreatureActionBase>>>>::~_Rb_tree<enum EActionRegisteredType, struct std::pair<enum EActionRegisteredType const, class CCountedPointer<class CCreatureActionBase>>, struct std::_Select1st<struct std::pair<enum EActionRegisteredType const, class CCountedPointer<class CCreatureActionBase>>>, struct std::less<enum EActionRegisteredType>, class std::allocator<struct std::pair<enum EActionRegisteredType const, class CCountedPointer<class CCreatureActionBase>>>>(void)
// Leaf: ??1?$_Rb_tree@W4EActionRegisteredType@@U?$pair@$$CBW4EActionRegisteredType@@V?$CCountedPointer@VCCreatureActionBase@@@@@std@@U?$_Select1st@U?$pair@$$CBW4EActionRegisteredType@@V?$CCountedPointer@VCCreatureActionBase@@@@@std@@@3@U?$less@W4EActionRegisteredType@@@3@V?$allocator@U?$pair@$$CBW4EActionRegisteredType@@V?$CCountedPointer@VCCreatureActionBase@@@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00696D60
// Name: calls the landed _M_erase of this tree at 00696970.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x00696970 + pair order. Was ??1CRetailTree_erase00696970@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x00696970 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/EActionRegisteredType.h"
#include "engine/CCountedPointer.h"
class CCreatureActionBase;

template std::_Rb_tree<EActionRegisteredType, std::pair<EActionRegisteredType const, CCountedPointer<CCreatureActionBase > >, std::_Select1st<std::pair<EActionRegisteredType const, CCountedPointer<CCreatureActionBase > > >, std::less<EActionRegisteredType >, std::allocator<std::pair<EActionRegisteredType const, CCountedPointer<CCreatureActionBase > > > >::~_Rb_tree();
