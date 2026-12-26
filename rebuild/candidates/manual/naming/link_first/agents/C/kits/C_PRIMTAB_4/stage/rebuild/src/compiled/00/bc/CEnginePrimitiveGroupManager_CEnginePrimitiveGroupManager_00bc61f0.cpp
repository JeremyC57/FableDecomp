// CEnginePrimitiveGroupManager::CEnginePrimitiveGroupManager(CArray<CEngineScene*>& scenes) -- the base constructor, then this class's table
// Leaf: ??0CEnginePrimitiveGroupManager@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BC61F0, 25 bytes. Class table 0x012A66AC (13 slots). Name: Ego_r.pdb and FableWin.pdb.
// Callee: CEnginePrimitiveManagerOcclusionBase::CEnginePrimitiveManagerOcclusionBase(CArray<CEngineScene*>&) 0x00B90270.
// Destructors: compiler-generated in both PDBs; the deleting destructor 0x00BC67B0 calls that of the base, 0x00B38590, directly.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_IMPLICIT_DTOR
#define FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS
#define FABLE_RETAIL_CENGINEPRIMITIVEGROUPMANAGER_IMPLICIT_DTOR
#include "engine/CEnginePrimitiveGroupManager.h"

CEnginePrimitiveGroupManager::CEnginePrimitiveGroupManager(CArray<CEngineScene*>& scenes)
    : CEnginePrimitiveManagerOcclusionBase(scenes)
{
}
