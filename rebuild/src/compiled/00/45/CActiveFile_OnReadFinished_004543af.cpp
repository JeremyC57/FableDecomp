// std::_Rb_tree<long, pair<const long, CCharString>, ..>::~_Rb_tree() -- clear (out of line 0x00453607), then free the header node
// Leaf: ??1?$_Rb_tree@JU?$pair@$$CBJVCCharString@@@std@@U?$_Select1st@U?$pair@$$CBJVCCharString@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCCharString@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004543AF, 23 bytes, thiscall; size TU
// Identity: its only call is ~CGlobalDef 0x00458A4F at +0xF4 = Ego_r.pdb CGlobalDef::ConversationCameras, map<long, CCharString>. The 5-byte jump
//   0x00454AEA to this address is ~map (ruling RC1), so the body is ~_Rb_tree.
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#include "fable_string.h"
#include "stlport/fable_map.h"
namespace std {
template _Rb_tree<long, pair<const long, CCharString>, _Select1st<pair<const long, CCharString> >, less<long>, allocator<pair<const long, CCharString> > >::~_Rb_tree();
} // namespace std
