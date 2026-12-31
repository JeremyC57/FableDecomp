// std::map<long, CCharString>::clear() -- STLport 4.6 _map.h clear(): _M_t.clear() inline (when the tree holds nodes, _M_erase 0x00451B4B on the root,
//   then the header's left / parent / right reset and the count zeroed)
// Leaf: ?clear@?$map@JVCCharString@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCCharString@@@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F9A50, 51 bytes, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Name: the callee 0x00451B4B is _M_erase of map<long, CCharString>; the address stands among the functions of CProfileManager, whose member IDToProfileName is
//   that map (Ego_r.pdb +0x58). The tree's own clear is 0x00453607, so this is the clear of the container (the pair 0x004AC190 / 0x00708DD0 of set<CCharString> is the same case).
// Form: explicit instantiation of the shared stlport/fable_map.h template (its clear is _M_t.clear(), expanded here). The switch gives the tree's own clear the size state of its home 0x00453607,
//   so that the unused copy in this unit has the home's 41 bytes.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_STLP_TREE_LONG_CCHARSTRING_CLEAR_SIZE_OWNER
#include "stlport/fable_map.h"
template void std::map<long, CCharString>::clear();
