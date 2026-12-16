#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "stlport/fable_map.h"
#include "engine/C3DVector.h"
class C3DAngles {                                       // trivially copyable
public:
    float X, Y, Z;
};
class CScriptedMapBrush {
public:
    class CThingPosAndOrientation {                     // Ego_r.pdb, 24 bytes
    public:
        C3DVector Position;                             // +0x00
        C3DAngles FacingAngles;                         // +0x0c
    };
};
typedef std::_Rb_tree<unsigned __int64, std::pair<const unsigned __int64, CScriptedMapBrush::CThingPosAndOrientation>, std::_Select1st<std::pair<const unsigned __int64, CScriptedMapBrush::CThingPosAndOrientation> >, std::less<unsigned __int64 >, std::allocator<std::pair<const unsigned __int64, CScriptedMapBrush::CThingPosAndOrientation> > > CPortTree;
template CPortTree::iterator CPortTree::_M_insert(std::_Rb_tree_node_base*, std::_Rb_tree_node_base*, const std::pair<const unsigned __int64, CScriptedMapBrush::CThingPosAndOrientation>&, std::_Rb_tree_node_base*);
