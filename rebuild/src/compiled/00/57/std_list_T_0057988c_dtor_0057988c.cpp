// std::_Rb_tree<CCharString, pair<const CCharString, unsigned long>, ..>::~_Rb_tree() -- clears every node (0x005795C3, a call), then frees the header node
// Leaf: ??1?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@K@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@K@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@K@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0057988C, 23 bytes, thiscall, compiled for size.
// Type: the map CTCInventoryExperience::TutorialSoundHandles (Ego_r.pdb), destroyed by ~CTCInventoryExperience 0x0057846F. The 5-byte jump 0x00579B23 is the destructor of the map.
// Callees: _Rb_tree::clear 0x005795C3, free 0x00BFEA14. Form of the landed 0x004517A4.
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#include "fable_string.h"
#include "stlport/fable_map.h"
template std::_Rb_tree<CCharString, std::pair<const CCharString, unsigned long>, std::_Select1st<std::pair<const CCharString, unsigned long> >, std::less<CCharString>, std::allocator<std::pair<const CCharString, unsigned long> > >::~_Rb_tree();
