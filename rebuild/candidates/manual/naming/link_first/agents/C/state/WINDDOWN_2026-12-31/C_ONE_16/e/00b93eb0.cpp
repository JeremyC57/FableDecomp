// CEngineSceneGrid::CEngineSceneGrid(unsigned long) -- the grid level, no neighbour levels, the side length 1 << level and Size * Size empty cell pointers
// Leaf: ??0CEngineSceneGrid@@AAE@K@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B93EB0, 1674 bytes.
// Name and access: Ego_r.pdb and FableWin.pdb (private; the map is a friend).
// Shape: the empty member initialisers set the vector before the body, and Size is stored last, after `mov ecx,eax`.
// Callees: CBaseClassNonCopyable 0x0099A2F0, vector::resize 0x00B97A80. The class table 0x012A3E58 names the deleting destructor 0x00B97A60, a thin row on this unit.
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_CENGINESCENEMAP_RESIZELEVELS
#define FABLE_RETAIL_CENGINESCENEGRID_DTOR_DECL
#define FABLE_RETAIL_CENGINESCENEGRID_CTOR_HOME
#include "rebuild_abi.h"
#include "engine/CEngineSceneMap.h"
namespace {
// Fidelity: scaffolding, not retail: makes the compiler write the constructor above from its body in the header; internal to this TU, never called.
struct ReferenceConstructor { static CEngineSceneGrid* Make(unsigned long level); };
CEngineSceneGrid* ReferenceConstructor::Make(unsigned long level) { return new CEngineSceneGrid(level); }
}
