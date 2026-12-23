// Leaf: ??1CRetailTree_erase004cf810@@QAE@XZ
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "stlport/fable_map.h"
typedef std::_Rb_tree<unsigned long, unsigned long, std::_Identity<unsigned long>, std::less<unsigned long>, std::allocator<unsigned long> > TTree;
struct CRetailTree_erase004cf810 {
    unsigned long storage[3];
    ~CRetailTree_erase004cf810();
};
CRetailTree_erase004cf810::~CRetailTree_erase004cf810() { ((TTree*)this)->~TTree(); }
