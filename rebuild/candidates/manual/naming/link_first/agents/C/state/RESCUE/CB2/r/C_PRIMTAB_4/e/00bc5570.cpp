// CEnginePrimitiveChangerManager::CEnginePrimitiveChangerManager(CArray<CEngineScene*>& scenes) -- base constructor, then add the "EnableChangingPrimitives" console variable
// Leaf: ??0CEnginePrimitiveChangerManager@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BC5570, 62 bytes, thiscall, `ret 4`, no EH frame. Class table 0x012A65D4 (RTTI .?AVCEnginePrimitiveChangerManager@@), 13 slots.
// Callees: CEnginePrimitiveManager::CEnginePrimitiveManager(CArray<CEngineScene*>&) 0x00BACDB0, CCharString 0x0099EBF0 / 0x0099EAE0,
//   CEnginePrimitiveManager::AddEnableConsoleVariable(const CCharString&) 0x00BACD80 (the Ego_r.pdb name; a retail no-op, `ret 4`).
// Shape (family L115): the literal goes through the implicit const char* -> const CCharString& conversion; the temporary lives in the dead argument slot.
// Destructors: both PDBs flag those of this class, CEnginePrimitiveManager and CEnginePrimitiveRenderUtil as compiler-generated, so the deleting destructor 0x00BC5E10
//   (a thin row on this unit) calls ~CBaseClassNonCopyable 0x0099A300, as retail does.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_IMPLICIT_DTOR
#define FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS
#define FABLE_RETAIL_CENGINEPRIMITIVECHANGERMANAGER_IMPLICIT_DTOR
#include "engine/CEnginePrimitiveChangerManager.h"

CEnginePrimitiveChangerManager::CEnginePrimitiveChangerManager(CArray<CEngineScene*>& scenes)
    : CEnginePrimitiveManager(scenes)
{
    AddEnableConsoleVariable("EnableChangingPrimitives");
}
