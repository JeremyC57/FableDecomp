#ifndef FABLE_ENGINE_CENGINESCENERENDERSTATS_H
#define FABLE_ENGINE_CENGINESCENERENDERSTATS_H

#include "rebuild_abi.h"

// Ego_r CEngineSceneRenderStats, size 28. FableWin updates these members
// in the debug renderer.
class CEngineSceneRenderStats {
public:
    unsigned long StaticPrimitivesRendered;
    unsigned long MovingPrimitivesRendered;
    unsigned long StaticPrimitivesTouched;
    unsigned long MovingPrimitivesTouched;
    unsigned long VisibleCells;
    unsigned long BoundingBoxTests;
    unsigned long BoundingSphereTests;
#ifdef FABLE_RETAIL_CENGINESCENERENDERSTATS_CTOR
    // Opt-in (rows 0x00B94060, 0x00B942A0, 0x00B943F0): the default constructor, seven zeros. Fable.exe's
    // map<EEngineRenderLayer, CEngineSceneRenderStats>::operator[] 0x00B97B60 builds its new value with it (0x00B97B9E).
    CEngineSceneRenderStats()
        : StaticPrimitivesRendered(0), MovingPrimitivesRendered(0), StaticPrimitivesTouched(0), MovingPrimitivesTouched(0),
          VisibleCells(0), BoundingBoxTests(0), BoundingSphereTests(0) { }
#endif
};

FABLE_STATIC_ASSERT_AT(19, sizeof(CEngineSceneRenderStats) == 28);

#endif
