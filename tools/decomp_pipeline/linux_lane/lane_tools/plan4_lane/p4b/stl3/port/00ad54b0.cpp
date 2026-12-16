#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_EQUAL_BODY
#include "stlport/fable_map.h"
struct SCountInfo;
#include "engine/CCountedPointer.h"
namespace QuadricOptimiserInternals { class CVertexPairContraction; }
typedef std::pair<const float, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> > V;
typedef std::_Rb_tree<float, V, std::_Select1st<V>, std::less<float>, std::allocator<V> > CPortTree;
template CPortTree::iterator CPortTree::insert_equal(const V&);
