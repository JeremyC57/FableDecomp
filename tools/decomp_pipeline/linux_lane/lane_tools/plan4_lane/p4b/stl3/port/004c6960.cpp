#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "stlport/fable_map.h"
class CBulletTimeManager {
public:
    class CBulletTimeInfo {                                  // Ego_r.pdb, 8 bytes
    public:
        float Multiplier;                                    // +0x0
        float SoundPitch;                                    // +0x4
    };
};
typedef std::_Rb_tree<void*, std::pair<void* const, CBulletTimeManager::CBulletTimeInfo>, std::_Select1st<std::pair<void* const, CBulletTimeManager::CBulletTimeInfo> >, std::less<void* >, std::allocator<std::pair<void* const, CBulletTimeManager::CBulletTimeInfo> > > CPortTree;
template CPortTree::iterator CPortTree::_M_insert(std::_Rb_tree_node_base*, std::_Rb_tree_node_base*, const std::pair<void* const, CBulletTimeManager::CBulletTimeInfo>&, std::_Rb_tree_node_base*);
