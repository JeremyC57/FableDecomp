// public: std::_Rb_tree_iterator<std::pair<EObjectAugmentationType const, long>, std::_Const_traits<std::pair<EObjectAugmentationType const, long>>> __thiscall std::_Rb_tree<EObjectAugmentationType, std::pair<EObjectAugmentationType const, long>, std::_Select1st<std::pair<EObjectAugmentationType const
// Leaf: ??$find@W4EObjectAugmentationType@@@?$_Rb_tree@W4EObjectAugmentationType@@U?$pair@$$CBW4EObjectAugmentationType@@J@std@@U?$_Select1st@U?$pair@$$CBW4EObjectAugmentationType@@J@std@@@3@U?$less@W4EObjectAugmentationType@@@3@V?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@J@std@@@3@@std@@QBE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4EObjectAugmentationType@@J@std@@U?$_Const_traits@U?$pair@$$CBW4EObjectAugmentationType@@J@std@@@2@@1@ABW4EObjectAugmentationType@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007C2B30, 71 bytes.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#define FABLE_RETAIL_STLP_TREE_DEC_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST_REVERSE
#define FABLE_RETAIL_STLP_MAP_REVERSE
#include "engine/EObjectAugmentationType.h"
#include "stlport/fable_map.h"

// STLport's search, expanded in find below; its own home 0x005CC04A is a size-mode copy, so the body stands here in that mode.
typedef std::pair<EObjectAugmentationType const, long> TAugmentationPair;
typedef std::_Rb_tree<EObjectAugmentationType, TAugmentationPair, std::_Select1st<TAugmentationPair>, std::less<EObjectAugmentationType>, std::allocator<TAugmentationPair> > TAugmentationTree;
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
namespace std {
template <> template <>
inline _Rb_tree_node<TAugmentationPair>* TAugmentationTree::_M_find<EObjectAugmentationType>(const EObjectAugmentationType& key) const
{
    _Link_type y = this->_M_header._M_data;
    _Link_type x = _M_root();
    while (x != 0) {
        if (!_M_key_compare(_S_key(x), key)) { y = x; x = _S_left(x); }
        else x = _S_right(x);
    }
    if (y == this->_M_header._M_data || _M_key_compare(key, _S_key(y)))
        y = this->_M_header._M_data;
    return y;
}
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif

template std::_Rb_tree_iterator<std::pair<EObjectAugmentationType const, long>, std::_Const_traits<std::pair<EObjectAugmentationType const, long> > > std::_Rb_tree<EObjectAugmentationType, std::pair<EObjectAugmentationType const, long>, std::_Select1st<std::pair<EObjectAugmentationType const, long> >, std::less<EObjectAugmentationType>, std::allocator<std::pair<EObjectAugmentationType const, long> > >::find<EObjectAugmentationType>(EObjectAugmentationType const &) const;
