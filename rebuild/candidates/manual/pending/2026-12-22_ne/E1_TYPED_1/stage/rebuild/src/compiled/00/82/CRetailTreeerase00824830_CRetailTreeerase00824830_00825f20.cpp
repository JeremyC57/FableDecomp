// std::set::~set() -- STLport 4.6 container destructor: the member tree's destructor inline (_M_erase 0x00824830 on the root, header reset, count
//   zeroed, header node freed)
// Leaf: ??1?$set@_KU?$less@_K@std@@V?$allocator@_K@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00825F20, 66 bytes; unreferenced (no call, jump or address in Fable.exe).
// Type: std::set<unsigned __int64, std::less<unsigned __int64>, std::allocator<unsigned __int64> >, the type of the landed callee 0x00824830
//   (_M_erase).
// Name: FableWin.pdb, edit_control_centre.obj. Order: of the two bodies over this callee this is the higher; VC7.1 writes a called function before
//   its caller, and ~set calls ~_Rb_tree (EXTRA_RULES 2026-12-23).
// Was the stand-in ??1CRetailTree_erase00824830@@QAE@XZ, shared with 0x00825830.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_compiler.h"
#include "stlport/fable_map.h"

void DestroySetOfUInt64(std::set<unsigned __int64, std::less<unsigned __int64 >, std::allocator<unsigned __int64 > >* container) { container->std::set<unsigned __int64, std::less<unsigned __int64 >, std::allocator<unsigned __int64 > >::~set(); }   // emits the implicit destructor as its own COMDAT
