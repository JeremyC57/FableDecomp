// std::map::~map() -- STLport 4.6 container destructor: the member tree's destructor inline (_M_erase 0x005286D0 on the root, header reset, count
//   zeroed, header node freed)
// Leaf: ??1?$map@_KU?$pair@VCCharString@@VCWideString@@@std@@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KU?$pair@VCCharString@@VCWideString@@@std@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052AF40, 66 bytes; unreferenced (no call, jump or address in Fable.exe).
// Type: std::map<unsigned __int64, std::pair<CCharString, CWideString>, std::less<unsigned __int64>, std::allocator<std::pair<unsigned __int64 const,
//   std::pair<CCharString, CWideString> > > >, the type of the landed callee 0x005286D0 (_M_erase).
// Name: FableWin.pdb, thing_manager.obj. Order: this body directly follows the container's constructor 0x0052AF00; VC7.1 emits a container's
//   constructor and destructor together (ruling R-B1-2).
// Was the stand-in ??1CRetailTree_erase005286d0@@QAE@XZ, shared with 0x00529FB0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "fable_string.h"
#include "stlport/fable_map.h"

template std::map<unsigned __int64, std::pair<CCharString, CWideString >, std::less<unsigned __int64 >, std::allocator<std::pair<unsigned __int64 const, std::pair<CCharString, CWideString > > > >::~map();
