// std::map::~map() -- STLport 4.6 container destructor: the member tree's destructor inline (_M_erase 0x00782FE0 on the root, header reset, count
//   zeroed, header node freed)
// Leaf: ??1?$map@_KV?$CIntelligentPointer@VCThing@@@@U?$less@_K@std@@V?$allocator@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00783FF0, 66 bytes; called by CTCBoastingCrowdControl's deleting destructor 0x00784180.
// Type: std::map<unsigned __int64, CIntelligentPointer<CThing>, std::less<unsigned __int64>, std::allocator<std::pair<unsigned __int64 const,
//   CIntelligentPointer<CThing> > > >, the type of the callee 0x00782FE0 (_M_erase).
// Name: FableWin.pdb, tc_boasting_crowd_control.obj. Order: this body directly follows the container's constructor 0x00783FB0; VC7.1 emits a
//   container's constructor and destructor together (ruling R-B1-2).
// Was the stand-in ??1CRetailTree_erase00782fe0@@QAE@XZ, shared with 0x00783E60.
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
