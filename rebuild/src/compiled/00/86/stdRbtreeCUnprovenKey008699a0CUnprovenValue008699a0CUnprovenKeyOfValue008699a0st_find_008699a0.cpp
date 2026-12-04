// Leaf: ?find@?$_Rb_tree@W4EObjectAugmentationType@@U?$pair@$$CBW4EObjectAugmentationType@@M@std@@U?$_Select1st@U?$pair@$$CBW4EObjectAugmentationType@@M@std@@@3@U?$less@W4EObjectAugmentationType@@@3@V?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@M@std@@@3@@std@@QBE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4EObjectAugmentationType@@M@std@@U?$_Const_traits@U?$pair@$$CBW4EObjectAugmentationType@@M@std@@@2@@2@ABW4EObjectAugmentationType@@@Z
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#include "engine/EObjectAugmentationType.h"
#include "stlport/fable_map.h"

typedef std::pair<const EObjectAugmentationType, float> AugmentationResponse;
typedef std::_Rb_tree<EObjectAugmentationType, AugmentationResponse,
    std::_Select1st<AugmentationResponse>, std::less<EObjectAugmentationType>,
    std::allocator<AugmentationResponse> > AugmentationTree;

template AugmentationTree::const_iterator AugmentationTree::find(const EObjectAugmentationType&) const;
