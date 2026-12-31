// std::_Rb_tree<CCharString, pair<const CCharString, EScriptActiveStatus>, ..>::_M_find(const CCharString&) const -- the node with this key, or the header
// Leaf: ??$_M_find@VCCharString@@@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@W4EScriptActiveStatus@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@W4EScriptActiveStatus@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@W4EScriptActiveStatus@@@std@@@3@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@W4EScriptActiveStatus@@@std@@@1@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CD2B1C, 92 bytes.
// Name: Ego_r.pdb. The node value is pair<const CCharString, EScriptActiveStatus> (8 bytes).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS
#define FABLE_RETAIL_STLP_LESS_CCHARSTRING_SIZE_BODY   // the copy of less<CCharString> as in its home 0x0042AAB3
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_MENU_BASICSTRING_SPEED_OWNER_PASS29   // CBasicString<char>::operator< in the speed mode of its home 0x00429950
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/EScriptActiveStatus.h"
#ifdef _MSC_VER
#pragma optimize("s", on)   // size mode with a frame, as the whole script object in Fable.exe
#pragma optimize("y", off)
#endif
template std::_Rb_tree_node<std::pair<CCharString const, EScriptActiveStatus > > * std::_Rb_tree<CCharString, std::pair<CCharString const, EScriptActiveStatus >, std::_Select1st<std::pair<CCharString const, EScriptActiveStatus > >, std::less<CCharString>, std::allocator<std::pair<CCharString const, EScriptActiveStatus > > >::_M_find<CCharString>(CCharString const &) const;
