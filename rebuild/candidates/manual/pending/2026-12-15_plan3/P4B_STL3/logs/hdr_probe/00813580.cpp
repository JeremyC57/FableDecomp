#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "stlport/fable_map.h"
class CBaseObject;
class CThingAICreature;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CGroupMemberData {                                     // 0x14 bytes (Ego_r.pdb)
public:
    CIntelligentPointer<const CThingAICreature> PMember;     // +0x00
    bool IsActive;                                           // +0x08
    unsigned long JoinedFrame;                               // +0x0C
    unsigned long DeactivatedFrame;                          // +0x10
};
typedef std::_Rb_tree<unsigned __int64, std::pair<const unsigned __int64, CGroupMemberData>, std::_Select1st<std::pair<const unsigned __int64, CGroupMemberData> >, std::less<unsigned __int64 >, std::allocator<std::pair<const unsigned __int64, CGroupMemberData> > > CPortTree;
template CPortTree::iterator CPortTree::_M_insert(std::_Rb_tree_node_base*, std::_Rb_tree_node_base*, const std::pair<const unsigned __int64, CGroupMemberData>&, std::_Rb_tree_node_base*);
