// std::multimap::~multimap() -- STLport 4.6 container destructor: the member tree's destructor inline (_M_erase 0x00869BB0 on the root, header reset,
//   count zeroed, header node freed)
// Leaf: ??1?$multimap@V?$CDefPointer@$$CBVCArmourDef@@@@MV?$CCompareDefPointer@$$CBVCArmourDef@@M@@V?$allocator@U?$pair@$$CBV?$CDefPointer@$$CBVCArmourDef@@@@M@std@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00869F00, 66 bytes; unreferenced (no call, jump or address in Fable.exe).
// Type: std::multimap<CDefPointer<CArmourDef const>, float, CCompareDefPointer<CArmourDef const, float>,
//   std::allocator<std::pair<CDefPointer<CArmourDef const> const, float> > >, the type of the landed callee 0x00869BB0 (_M_erase).
// Name: FableWin.pdb, hit_parameters.obj. Order: this body directly follows the container's constructor 0x00869EC0; VC7.1 emits a container's
//   constructor and destructor together (ruling R-B1-2).
// A multimap, not a map: the constructor 0x00869EC0 is multimap's.
// Was the stand-in ??1CRetailTree_erase00869bb0@@QAE@XZ, shared with 0x00869E70.
#define FABLE_RETAIL_STLP_MULTIMAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_compiler.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "stlport/fable_map.h"
#include "engine/CCompareDefPointer.h"
#include "engine/CArmourDef.h"

// Fidelity: STLport's multimap declares no destructor; the opt-in declares it and this empty body stands for the compiler's (as in 0x00AD6650).
template <class K, class V, class Compare, class A>
std::multimap<K, V, Compare, A>::~multimap()
{
}

template std::multimap<CDefPointer<CArmourDef const >, float, CCompareDefPointer<CArmourDef const, float >, std::allocator<std::pair<CDefPointer<CArmourDef const > const, float > > >::~multimap();
