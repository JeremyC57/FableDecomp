// Original STLport erase-by-key, CBulletTimeManager::BulletTimeInfoMap.
// Leaf: ?erase@?$_Rb_tree@PAXU?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@std@@U?$_Select1st@U?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@std@@@2@U?$less@PAX@2@V?$allocator@U?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@std@@@2@@std@@QAEIABQAX@Z
// Flags:
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27   // 0x004292C0
#define FABLE_RETAIL_STLP_MAP_EMPTY
#define FABLE_RETAIL_STLP_SET_EMPTY
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE                     // distance, __distance 0x004C65D0
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_DISTANCE
#define FABLE_RETAIL_STLP_TREE_POSTINC
#define FABLE_RETAIL_CBULLETTIMEMANAGER
#define FABLE_RETAIL_CBULLETTIMEMANAGER_INTERPOLATE
#include "engine/CBulletTimeManager.h"

typedef std::pair<void* const, CBulletTimeManager::CBulletTimeInfo> CBulletTimeInfoMapValue;
template unsigned int std::_Rb_tree<void*, CBulletTimeInfoMapValue, std::_Select1st<CBulletTimeInfoMapValue>, std::less<void*>, std::allocator<CBulletTimeInfoMapValue> >::erase(void* const&);
