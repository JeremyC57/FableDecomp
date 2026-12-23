// std::map::~map() -- STLport 4.6 container destructor: the member tree's destructor inline (_M_erase 0x00696970 on the root, header reset, count
//   zeroed, header node freed)
// Leaf: ??1?$map@W4EActionRegisteredType@@V?$CCountedPointer@VCCreatureActionBase@@@@U?$less@W4EActionRegisteredType@@@std@@V?$allocator@U?$pair@$$CBW4EActionRegisteredType@@V?$CCountedPointer@VCCreatureActionBase@@@@@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00696EB0, 66 bytes; unreferenced (no call, jump or address in Fable.exe).
// Type: std::map<EActionRegisteredType, CCountedPointer<CCreatureActionBase>, std::less<EActionRegisteredType>,
//   std::allocator<std::pair<EActionRegisteredType const, CCountedPointer<CCreatureActionBase> > > >, the type of the landed callee 0x00696970
//   (_M_erase).
// Name: FableWin.pdb, creature_action_base.obj. Order: this body directly follows the container's constructor 0x00696E70; VC7.1 emits a container's
//   constructor and destructor together (ruling R-B1-2).
// Was the stand-in ??1CRetailTree_erase00696970@@QAE@XZ, shared with 0x00696D60.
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
