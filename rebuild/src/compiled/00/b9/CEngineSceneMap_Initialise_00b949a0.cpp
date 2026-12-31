// CEngineSceneMap::Initialise(CEngineScene*, unsigned long, const C2DBoxF&) -- the scene, the level limit and the covered area; one grid level, a new CEngineSceneGrid of level 0
// Leaf: ?Initialise@CEngineSceneMap@@QAEXPAVCEngineScene@@KABVC2DBoxF@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B949A0, 135 bytes.
// Name and access: Ego_r.pdb and FableWin.pdb.
// Callees: vector::resize 0x00B98170, ~CCountedPointer 0x00B95420, operator new 0x00BFEAA3, CEngineSceneGrid 0x00B93EB0, Reset 0x00B95A30.
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CENGINESCENEMAP_CTOR
#define FABLE_RETAIL_CENGINESCENEMAP_CTOR_DECL_ONE
#define FABLE_RETAIL_GROUP_REMAP_PASS29
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_FILL_FASTCALL
#define FABLE_RETAIL_STLP_PASS22_COPY_BACKWARD_FASTCALL
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CENGINESCENEMAP_RESIZELEVELS
#define FABLE_RETAIL_CENGINESCENEGRID_DTOR_DECL
#define FABLE_RETAIL_CENGINESCENEGRID_CTOR_DECL_ONE
#include "rebuild_abi.h"
#include "engine/CEngineSceneMap.h"
extern template void CCountedPointer<CEngineSceneGrid>::Reset(CEngineSceneGrid*);   // 0x00B95A30, called
void CEngineSceneMap::Initialise(CEngineScene* scene, unsigned long max_levels, const C2DBoxF& area)
{
    Scene = scene;
    MaxLevels = max_levels;
    Area = area;
    GridLevels.resize(1, CCountedPointer<CEngineSceneGrid>());
    GridLevels[0].Reset(new CEngineSceneGrid(0));
}
