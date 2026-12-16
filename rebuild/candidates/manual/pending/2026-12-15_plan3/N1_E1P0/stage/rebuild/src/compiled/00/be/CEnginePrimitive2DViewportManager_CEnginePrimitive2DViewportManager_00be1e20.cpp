// 00be1e20 CEnginePrimitive2DViewportManager::CEnginePrimitive2DViewportManager
// Leaf: ??0CEnginePrimitive2DViewportManager@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z
// Evidence: both PDBs exact ctor; donor02e901f0; retail RTTI vtable012a7ed8.
// Kit N1_E1P0 (PLAN3 E1, round 11; parent-first, EXTRA_RULES N1_TCP-2): both PDBs' type records mark ~CEnginePrimitive2DViewportManager, ~CEnginePrimitiveManager and
//   ~CEnginePrimitiveRenderUtil `public virtual compiler-generated`, so the opt-ins FABLE_RETAIL_CENGINEPRIMITIVE2DVIEWPORTMANAGER_IMPLICIT_DTOR,
//   FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS and FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_IMPLICIT_DTOR leave them implicit: this unit's
//   ??_GCEnginePrimitive2DViewportManager (EQ at 0x00BE25D0; its Option S thin row follows in kit N1_E1EN) now calls ~CBaseClassNonCopyable 0x0099A300 as retail does.
//   The constructor's bytes are unchanged.
#define FABLE_RETAIL_CENGINEPRIMITIVE2DVIEWPORTMANAGER
#define FABLE_RETAIL_CENGINEPRIMITIVE2DVIEWPORTMANAGER_IMPLICIT_DTOR
#define FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_IMPLICIT_DTOR
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGER_SUBPRIMITIVE
#define FABLE_RETAIL_C2DALPHAMASKINFO_RESET
#include "engine/CEnginePrimitive2DViewportManager.h"
CEnginePrimitive2DViewportManager::CEnginePrimitive2DViewportManager(CArray<CEngineScene*>& scenes)
    : CEnginePrimitiveManager(scenes)
{
}