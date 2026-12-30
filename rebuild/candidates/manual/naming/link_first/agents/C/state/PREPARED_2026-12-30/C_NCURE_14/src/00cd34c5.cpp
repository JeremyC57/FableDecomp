// std::_Rb_tree<int, pair<const int, CCharString>, ...>::insert_unique(iterator position, const value_type& v) -- STLport hinted unique insert of map<int, CCharString>: begin / end / interior hint cases, falling back on the unhinted insert_unique when the hint does not bracket v
// Leaf: ?insert_unique@?$_Rb_tree@HU?$pair@$$CBHVCCharString@@@std@@U?$_Select1st@U?$pair@$$CBHVCCharString@@@std@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHVCCharString@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBHVCCharString@@@std@@U?$_Nonconst_traits@U?$pair@$$CBHVCCharString@@@std@@@2@@2@U32@ABU?$pair@$$CBHVCCharString@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CD34C5, 319 bytes, thiscall `ret 0Ch` (hidden iterator result, position, v), frame pointer.
// Identity (proven): its only caller is the jump-free forwarder 0x00CD36C2, bound ?insert@?$map@J...QAE?AU?$_Rb_tree_iterator@...@U32@ABU?$pair@...
//   (map<long, CCharString>::insert(iterator, const value_type&) -> _M_t.insert_unique(position, v)).
// Callees: _Rb_global<bool>::_M_increment 0x004292C0 / _M_decrement 0x004294E2 (cdecl, the iterator steps), _M_insert 0x00CD300B,
//   insert_unique(const value_type&) 0x00CD3093.
// Shape (family K001, representative 0x0042C1C1): the landed speed-TU hinted insert 0x00AD5030 in a frame/size TU, its iterator
//   ++/-- going through the _Rb_global helpers; the signed key compares (jle / jl / setl). The helpers' STLport bodies are in
//   view and noinline (fable_map.h, FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY): VC7.1 then sees they write no memory and keeps v's key in a register across the steps.
// NF58 (round 7): the key is int, not long. Both PDB name sets carry the cutscene module's map<int, CCharString>
//   (?PlayCutsceneSound@@YIXAAV?$map@HVCCharString@@...@Z beside RunCutsceneMacro, whose operator[] 0x00CD3A16 reaches this tree
//   through the forwarder 0x00CD36C2), and map<long, CCharString> is already the separate COMDAT family at 0x00472A05 / 0x0047297F
//   (CPersistContext::TransferMap<CCharString,long>, Ego_r CGlobalDef::ConversationCameras): one instance has one address. Only the
//   two typedefs changed; the callees _M_insert 0x00CD300B / insert_unique 0x00CD3093 are re-authored on the same instance.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_map.h"
#ifdef _MSC_VER
#pragma optimize("y", off)
#pragma optimize("s", on)
#endif

typedef std::pair<const int, CCharString> TValue;
typedef std::_Rb_tree<int, TValue, std::_Select1st<TValue>, std::less<int>, std::allocator<TValue> > TTree;
template TTree::iterator TTree::insert_unique(TTree::iterator, const TValue&);
// The implicit instances of _Rb_global<bool> (0x004292C0, 0x004294E2: the size form without a frame pointer) take the mode at the end of the file.
#ifdef _MSC_VER
#pragma optimize("y", on)
#endif
