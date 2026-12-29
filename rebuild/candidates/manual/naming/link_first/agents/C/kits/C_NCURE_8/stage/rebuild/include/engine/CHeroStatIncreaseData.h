#ifndef FABLE_ENGINE_CHEROSTATINCREASEDATA_H
#define FABLE_ENGINE_CHEROSTATINCREASEDATA_H
// Original classes/signatures: both PDB type records in evidence/00839940.
#include "engine/EHeroExperienceStatCategory.h"
#include "stlport/fable_map.h"
class CHeroStatIncreaseData {public:std::map<EHeroExperienceStatCategory,float> StatIncreases;};
#if defined(FABLE_RETAIL_CHEROSTATINCREASEDATA_TREE_MERASE_SIZE_OWNER) && defined(_MSC_VER)
// Opt-in (rows 0x006DC1F0, 0x006DC450, 0x006DCBF0, 0x006DD1C0): _M_erase 0x004DA252 of the tree of StatIncreases is size code in Fable.exe, and
// these rows are speed code. The text is the one of STLport 4.6 _tree.c in stlport/fable_map.h; only the mode is its own, so other compilers use
// the shared text. No use of this member before this point. The last pragma goes back to the command line: no optimize pragma before this include.
#pragma optimize("s", on)
namespace std {
typedef pair<const EHeroExperienceStatCategory, float> CHeroStatIncreaseValue;
typedef _Rb_tree<EHeroExperienceStatCategory, CHeroStatIncreaseValue, _Select1st<CHeroStatIncreaseValue>, less<EHeroExperienceStatCategory>,
                 allocator<CHeroStatIncreaseValue> > CHeroStatIncreaseTree;
template<> inline void CHeroStatIncreaseTree::_M_erase(_Rb_tree_node<CHeroStatIncreaseValue>* x)
{
    while (x != 0) {
        _M_erase(static_cast<_Rb_tree_node<CHeroStatIncreaseValue>*>(x->_M_right));
        _Rb_tree_node<CHeroStatIncreaseValue>* y = static_cast<_Rb_tree_node<CHeroStatIncreaseValue>*>(x->_M_left);
        _Destroy(&x->_M_value_field);
        this->_M_header.deallocate(x, 1);
        x = y;
    }
}
}
#pragma optimize("", on)
#endif
#endif
