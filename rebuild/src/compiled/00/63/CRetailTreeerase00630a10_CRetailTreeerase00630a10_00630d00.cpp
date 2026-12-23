// std::_Rb_tree::~_Rb_tree() -- STLport 4.6 tree destructor: when the tree holds nodes _M_erase 0x00630A10 on the root, header reset, count zeroed;
//   then the header node freed
// Leaf: ??1?$_Rb_tree@W4ETableSprites@NUISystem@@U?$pair@$$CBW4ETableSprites@NUISystem@@J@std@@U?$_Select1st@U?$pair@$$CBW4ETableSprites@NUISystem@@J@std@@@4@U?$less@W4ETableSprites@NUISystem@@@4@V?$allocator@U?$pair@$$CBW4ETableSprites@NUISystem@@J@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00630D00, 66 bytes; unreferenced (no call, jump or address in Fable.exe).
// Type: std::_Rb_tree<NUISystem::ETableSprites, std::pair<NUISystem::ETableSprites const, long>, std::_Select1st<std::pair<NUISystem::ETableSprites
//   const, long> >, std::less<NUISystem::ETableSprites>, std::allocator<std::pair<NUISystem::ETableSprites const, long> > >, the type of the landed
//   callee 0x00630A10 (_M_erase).
// Order: of the two bodies over this callee the higher one, 0x00630F90, directly follows the container's constructor 0x00630F50 and is ~map; this one
//   is the tree's (ruling R-B1-2). _Rb_tree instances are in no PDB name set: descriptive_names.tsv.
// Was the stand-in ??1CRetailTree_erase00630a10@@QAE@XZ, shared with 0x00630F90.
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_C2DVECTOR
#include "stlport/fable_map.h"
#include "engine/NUISystem_CUIDef.h"

template std::_Rb_tree<NUISystem::ETableSprites, std::pair<NUISystem::ETableSprites const, long >, std::_Select1st<std::pair<NUISystem::ETableSprites const, long > >, std::less<NUISystem::ETableSprites >, std::allocator<std::pair<NUISystem::ETableSprites const, long > > >::~_Rb_tree();
