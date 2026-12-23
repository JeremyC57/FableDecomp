// std::map::~map() -- STLport 4.6 container destructor: the member tree's destructor inline (_M_erase 0x00553690 on the root, header reset, count
//   zeroed, header node freed)
// Leaf: ??1?$map@W4ETableSprites@NUISystem@@V?$CCountedPointer@VCComponent@NUISystem@@@@U?$less@W4ETableSprites@NUISystem@@@std@@V?$allocator@U?$pair@$$CBW4ETableSprites@NUISystem@@V?$CCountedPointer@VCComponent@NUISystem@@@@@std@@@5@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00553F20, 66 bytes; unreferenced (no call, jump or address in Fable.exe).
// Type: std::map<NUISystem::ETableSprites, CCountedPointer<NUISystem::CComponent>, std::less<NUISystem::ETableSprites>,
//   std::allocator<std::pair<NUISystem::ETableSprites const, CCountedPointer<NUISystem::CComponent> > > >, the type of the landed callee 0x00553690
//   (_M_erase).
// Name: FableWin.pdb, ui_table.obj. Order: this body directly follows the container's constructor 0x00553EE0; VC7.1 emits a container's constructor
//   and destructor together (ruling R-B1-2).
// Was the stand-in ??1CRetailTree_erase00553690@@QAE@XZ, shared with 0x00553C00.
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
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

template std::map<NUISystem::ETableSprites, CCountedPointer<NUISystem::CComponent >, std::less<NUISystem::ETableSprites >, std::allocator<std::pair<NUISystem::ETableSprites const, CCountedPointer<NUISystem::CComponent > > > >::~map();
