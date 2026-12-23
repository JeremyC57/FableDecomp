// Behaviour test for CSkeletalMorphResourceManager's scalar deleting destructor (0x004AE3B0), driven through the source
// object's Create/Destroy helpers: deleting the manager runs the CachedMorphs map destructor exactly once and frees
// the object.
#include <cstdio>

static int g_mapCtor = 0, g_mapDtor = 0;
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_FLASH_MAP_CTOR_DECL_PASS30
#include "../include/stlport/fable_map.h"
class CCharString;
class C3DSkeletalMorphTarget;
#include "../include/engine/CCountedPointer.h"
namespace std {
typedef map<CCharString, CCountedPointer<C3DSkeletalMorphTarget> > TMap;
template <> TMap::map() { ++g_mapCtor; }
template <> TMap::~map() { ++g_mapDtor; }
}

class CSkeletalMorphResourceManager;
CSkeletalMorphResourceManager* CreateSkeletalMorphResourceManager();
void DestroySkeletalMorphResourceManager(CSkeletalMorphResourceManager* manager);

int main()
{
    CSkeletalMorphResourceManager* m = CreateSkeletalMorphResourceManager();
    if (m == 0 || g_mapCtor != 1 || g_mapDtor != 0) { std::printf("004ae3b0_TEST FAIL create\n"); return 1; }
    DestroySkeletalMorphResourceManager(m);
    if (g_mapDtor != 1) { std::printf("004ae3b0_TEST FAIL destroy\n"); return 1; }
    std::printf("004ae3b0_TEST PASS\n");
    return 0;
}
