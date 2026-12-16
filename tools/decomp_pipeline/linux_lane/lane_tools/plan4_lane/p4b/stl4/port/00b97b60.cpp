#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#include <new>
#include "stlport/fable_map.h"

class CEngineSceneRenderStats {                 // 28 bytes (Ego_r.pdb; a class in the PDB name sets)
public:
    unsigned long StaticPrimitivesRendered;     // +0x00
    unsigned long MovingPrimitivesRendered;     // +0x04
    unsigned long StaticPrimitivesTouched;      // +0x08
    unsigned long MovingPrimitivesTouched;      // +0x0c
    unsigned long VisibleCells;                 // +0x10
    unsigned long BoundingBoxTests;             // +0x14
    unsigned long BoundingSphereTests;          // +0x18
    CEngineSceneRenderStats()
        : StaticPrimitivesRendered(0), MovingPrimitivesRendered(0), StaticPrimitivesTouched(0),
          MovingPrimitivesTouched(0), VisibleCells(0), BoundingBoxTests(0), BoundingSphereTests(0) { }
};

   // namespace std

enum EEngineRenderLayer { };
template CEngineSceneRenderStats& std::map<EEngineRenderLayer, CEngineSceneRenderStats>::operator[](const EEngineRenderLayer&);