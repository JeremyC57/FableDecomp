#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "stlport/fable_map.h"
class CRGBColour {                                           // Ego_r.pdb, 4 bytes
public:
    unsigned char B, G, R, A;
    void Set(unsigned char r, unsigned char g, unsigned char b, unsigned char a) { R = r; G = g; B = b; A = a; }
    CRGBColour(const CRGBColour& other) { Set(other.R, other.G, other.B, other.A); }
};
typedef std::_Rb_tree<void*, std::pair<void* const, CRGBColour>, std::_Select1st<std::pair<void* const, CRGBColour> >, std::less<void* >, std::allocator<std::pair<void* const, CRGBColour> > > CPortTree;
template CPortTree::iterator CPortTree::_M_insert(std::_Rb_tree_node_base*, std::_Rb_tree_node_base*, const std::pair<void* const, CRGBColour>&, std::_Rb_tree_node_base*);
