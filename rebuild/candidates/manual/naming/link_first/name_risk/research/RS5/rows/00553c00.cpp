// __thiscall std::_Rb_tree<enum NUISystem::ETableSprites, struct std::pair<enum NUISystem::ETableSprites const, class CCountedPointer<class NUISystem::CComponent>>, struct std::_Select1st<struct std::pair<enum NUISystem::ETableSprites const, class CCountedPointer<class NUISystem::CComponent>>>, struct std::less<enum NUISystem::ETableSprites>, class std::allocator<struct std::pair<enum NUISystem::ETableSprites const, class CCountedPointer<class NUISystem::CComponent>>>>::~_Rb_tree<enum NUISystem::ETableSprites, struct std::pair<enum NUISystem::ETableSprites const, class CCountedPointer<class NUISystem::CComponent>>, struct std::_Select1st<struct std::pair<enum NUISystem::ETableSprites const, class CCountedPointer<class NUISystem::CComponent>>>, struct std::less<enum NUISystem::ETableSprites>, class std::allocator<struct std::pair<enum NUISystem::ETableSprites const, class CCountedPointer<class NUISystem::CComponent>>>>(void)
// Leaf: ??1?$_Rb_tree@W4ETableSprites@NUISystem@@U?$pair@$$CBW4ETableSprites@NUISystem@@V?$CCountedPointer@VCComponent@NUISystem@@@@@std@@U?$_Select1st@U?$pair@$$CBW4ETableSprites@NUISystem@@V?$CCountedPointer@VCComponent@NUISystem@@@@@std@@@4@U?$less@W4ETableSprites@NUISystem@@@4@V?$allocator@U?$pair@$$CBW4ETableSprites@NUISystem@@V?$CCountedPointer@VCComponent@NUISystem@@@@@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00553C00
// Name: calls the landed _M_erase of this tree at 00553690.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x00553690 + pair order. Was ??1CRetailTree_erase00553690@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x00553690 has its own row.
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_NORMALISE
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTABLE_CONSTRUCT
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE
#include "engine/NUISystem_CTable.h"
#include "stlport/fable_map.h"

template std::_Rb_tree<NUISystem::ETableSprites, std::pair<NUISystem::ETableSprites const, CCountedPointer<NUISystem::CComponent > >, std::_Select1st<std::pair<NUISystem::ETableSprites const, CCountedPointer<NUISystem::CComponent > > >, std::less<NUISystem::ETableSprites >, std::allocator<std::pair<NUISystem::ETableSprites const, CCountedPointer<NUISystem::CComponent > > > >::~_Rb_tree();
