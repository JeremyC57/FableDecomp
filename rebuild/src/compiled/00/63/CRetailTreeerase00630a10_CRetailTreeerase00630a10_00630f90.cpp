// std::map::~map() -- STLport 4.6 container destructor: the member tree's destructor inline (_M_erase 0x00630A10 on the root, header reset, count
//   zeroed, header node freed)
// Leaf: ??1?$map@W4ETableSprites@NUISystem@@JU?$less@W4ETableSprites@NUISystem@@@std@@V?$allocator@U?$pair@$$CBW4ETableSprites@NUISystem@@J@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00630F90, 66 bytes; unreferenced (no call, jump or address in Fable.exe).
// Type: std::map<NUISystem::ETableSprites, long, std::less<NUISystem::ETableSprites>, std::allocator<std::pair<NUISystem::ETableSprites const, long>
//   > >, the type of the landed callee 0x00630A10 (_M_erase).
// Name: FableWin.pdb, ui_def1.obj. Order: this body directly follows the container's constructor 0x00630F50; VC7.1 emits a container's constructor
//   and destructor together (ruling R-B1-2).
// Was the stand-in ??1CRetailTree_erase00630a10@@QAE@XZ, shared with 0x00630D00.
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#include "fable_compiler.h"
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

template std::map<NUISystem::ETableSprites, long, std::less<NUISystem::ETableSprites >, std::allocator<std::pair<NUISystem::ETableSprites const, long > > >::~map();
