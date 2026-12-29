// std::map<int, CCharString>::map() -- STLport 4.6: the comparator and the allocator are built in one slot of the frame and passed to the constructor of the tree
// Leaf: ??0?$map@HVCCharString@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHVCCharString@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CD365E. Callee: _Rb_tree 0x00CD2D61.
// Name: PDB name sets.
#ifdef _MSC_VER
#pragma optimize("s", on)
#pragma optimize("y", off)
#endif
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_map.h"

template std::map<int, CCharString>::map();
#ifdef _MSC_VER
#pragma optimize("y", on)
#endif
