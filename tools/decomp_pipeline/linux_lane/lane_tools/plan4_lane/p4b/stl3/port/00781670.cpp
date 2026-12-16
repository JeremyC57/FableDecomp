#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_NOINLINE
#include "stlport/fable_map.h"
class CDefString { public: long TablePos; };
template <class T> class CCompareDefString { public: bool operator()(const CDefString& a, const CDefString& b) const { return a.TablePos < b.TablePos; } };
typedef std::pair<const CDefString, long> V;
typedef std::_Rb_tree<CDefString, V, std::_Select1st<V>, CCompareDefString<long>, std::allocator<V> > CPortTree;
template CPortTree::const_iterator CPortTree::find<CDefString>(const CDefString&) const;
