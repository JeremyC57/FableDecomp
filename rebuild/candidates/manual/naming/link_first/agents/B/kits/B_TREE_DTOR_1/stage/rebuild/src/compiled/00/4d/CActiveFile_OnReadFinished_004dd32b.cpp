// std::_Rb_tree<EObjectAugmentationType, pair<EObjectAugmentationType const, CDefString>, _Select1st<..>, less<EObjectAugmentationType> >::~_Rb_tree() -- STLport 4.6: clear the tree and free the header node
// Leaf: ??1?$_Rb_tree@W4EObjectAugmentationType@@U?$pair@$$CBW4EObjectAugmentationType@@VCDefString@@@std@@U?$_Select1st@U?$pair@$$CBW4EObjectAugmentationType@@VCDefString@@@std@@@3@U?$less@W4EObjectAugmentationType@@@3@V?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@VCDefString@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DD32B, 23 bytes, compiled for size.
// Identity (caller binding): ~CObjectAugmentationsDef 0x004ECAFD calls it for the maps LoopingSounds and InitSounds (Ego_r.pdb and FableWin.pdb types), 0x004DF8C6 is the 5-byte ~map that jumps here,
//   and it calls this tree's clear() 0x004DB99F. No PDB name set lists STLport instances. Was the free function OnReadFinished_6 (the label was propagated).
// The body is stlport/fable_map.h's; the explicit instantiation emits it as its own COMDAT.
#include "stlport/fable_map.h"
#include "engine/EObjectAugmentationType.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "engine/CDefString.h"
#pragma optimize("s", on)
template std::_Rb_tree<EObjectAugmentationType, std::pair<EObjectAugmentationType const, CDefString>, std::_Select1st<std::pair<EObjectAugmentationType const, CDefString> >, std::less<EObjectAugmentationType>, std::allocator<std::pair<EObjectAugmentationType const, CDefString> > >::~_Rb_tree();
