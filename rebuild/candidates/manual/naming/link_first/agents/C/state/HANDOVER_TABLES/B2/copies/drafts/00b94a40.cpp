// CEngineSceneMap::CEngineSceneMap(CEngineScene*, unsigned long, const C2DBoxF&) -- base CBase(), own vtable, empty GridLevels array, then Initialise(scene, maxLevels, area)
// Leaf: ??0CEngineSceneMap@@QAE@PAVCEngineScene@@KABVC2DBoxF@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B94A40, length 51 bytes.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0; CEngineSceneMap::Initialise(CEngineScene*, unsigned long,
// const C2DBoxF&) @ 0x00B949A0 (the manifest labels that body as the constructor: it stores the
// scene at +0x24 and MaxLevels at +0x14, copies the box into Area at +4 and builds the grid levels).
// Vtable 0x012A3E60 = CEngineSceneMap. Retail layout = Ego_r.pdb minus 4 after the CArray: Area
// +4, MaxLevels +0x14, GridLevels (CArray<CCountedPointer<CEngineSceneGrid>>, 12 bytes) +0x18,
// Scene +0x24; size 0x28. The manifest's "CColourConverter" label is propagated.
class CEngineScene;
class CEngineSceneGrid;

#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE   // ~vector of GridLevels, 0x00B97AF0, is called by the deleting destructor 0x00B98560
#include "engine/CBaseClassNonCopyable.h"          // constructor 0x0099A2F0
#include "engine/CCountedPointer.h"
#include "engine/CArray.h"

class C2DBoxF { public: float MinX, MinY, MaxX, MaxY; };

// The destructor is implicit: 0x00B98560 (its deleting destructor) destroys GridLevels and the base and stores no own vtable.
class CEngineSceneMap : public CBaseClassNonCopyable { public:
    C2DBoxF       Area;                                     // +0x04
    unsigned long MaxLevels;                                // +0x14
    CArray<CCountedPointer<CEngineSceneGrid> > GridLevels;  // +0x18
    CEngineScene* Scene;                                    // +0x24
    CEngineSceneMap(CEngineScene* scene, unsigned long maxLevels, const C2DBoxF& area);
    void Initialise(CEngineScene* scene, unsigned long maxLevels, const C2DBoxF& area);   // 0x00B949A0
};

CEngineSceneMap::CEngineSceneMap(CEngineScene* scene, unsigned long maxLevels, const C2DBoxF& area)
    : CBaseClassNonCopyable()
    , GridLevels()
{
    Initialise(scene, maxLevels, area);
}