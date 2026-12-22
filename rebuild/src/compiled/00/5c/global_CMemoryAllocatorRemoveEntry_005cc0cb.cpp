// std::_Rb_tree<NUISystem::CComponent*, pair<NUISystem::CComponent* const, long> >::erase(iterator) -- STLport 4.6: unlink one node, destroy and free it
// Leaf: ?erase@?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@J@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@J@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@J@std@@@4@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@QAVCComponent@NUISystem@@J@std@@U?$_Nonconst_traits@U?$pair@QAVCComponent@NUISystem@@J@std@@@2@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005CC0CB, 47 bytes, compiled for size.
// Identity (best evidence, one source): landed 0x005CC292 binds exactly this name.
//   No PDB name set lists STLport instances. Was the stand-in ?CMemoryAllocator_RemoveEntry@MapEraseState@@QAEXK@Z.
// The body is stlport/fable_map.h's; the explicit instantiation emits it as its own COMDAT.
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; }
// The size pragma follows the includes, as in the landed siblings: a template member takes the state at the end of the file.
#pragma optimize("s", on)
template void std::_Rb_tree<NUISystem::CComponent*, std::pair<NUISystem::CComponent* const, long>, std::_Select1st<std::pair<NUISystem::CComponent* const, long> >, std::less<NUISystem::CComponent*>, std::allocator<std::pair<NUISystem::CComponent* const, long> > >::erase(std::_Rb_tree_iterator<std::pair<NUISystem::CComponent* const, long>, std::_Nonconst_traits<std::pair<NUISystem::CComponent* const, long> > >);
