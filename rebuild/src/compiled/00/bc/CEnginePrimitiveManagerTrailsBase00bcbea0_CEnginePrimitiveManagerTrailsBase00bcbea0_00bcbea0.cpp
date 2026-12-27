// CEnginePrimitiveManagerSpriteTrails::~CEnginePrimitiveManagerSpriteTrails() -- destroy the vertex buffer pool at +0x14 (its base's class table, then the tree filer at +0x24 out of line), release the vertex shader at +0xc, then ~CBaseClassNonCopyable
// Leaf: ??1CEnginePrimitiveManagerSpriteTrails@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BCBEA0, length 58 bytes.
// Name: FableWin.pdb. The deleting destructor 0x00BCBE80 in slot 0 of the class table 0x012A6A10 (RTTI CEnginePrimitiveManagerSpriteTrails) calls it.
// Home: pick-any, because the original compiler wrote it (owner, 2026-12-19): both PDBs' type records flag the destructor as compiler-generated; the bytes store no class table
//   of the class itself, only those of its members and bases; the implicit form matches; the name is the PDB's.
// Callees: CEngineTreeFilerBase::~CEngineTreeFilerBase @ 0x00BF3160, the shader data's virtual deleting destructor (slot 0, flag 1), CBaseClassNonCopyable::~CBaseClassNonCopyable
//   @ 0x0099A300 (a tail jump). Class tables 0x012A69DC = CEngineDynamic3DResourceManager<...>, 0x0129B3D0 = CVertexShader, 0x0129A030 = CShaderBase.
#define FABLE_RETAIL_CSHADERBASE_PROTECTED
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_IMPLICIT_DTOR
#define FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS
#define FABLE_RETAIL_CENGINETREEFILER_INLINES
#define FABLE_RETAIL_CENGINETREEFILER_UNINITIALISE
#define FABLE_RETAIL_CENGINEVERTEXBUFFERPOOL_DTOR
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERSPRITETRAILS_IMPLICIT_DTOR
#include "engine/CEnginePrimitiveManagerSpriteTrails.h"

namespace {
// Fidelity: scaffolding, not retail: the destructor is the compiler's in retail; explicit calls make VC7.1 emit it. The first helper makes the compiler write it with its
// members' destructors expanded, as in Fable.exe; the second, without inlining, needs it as a function of its own. Never called.
void ExpandOne(CEnginePrimitiveManagerSpriteTrails& manager) { manager.CEnginePrimitiveManagerSpriteTrails::~CEnginePrimitiveManagerSpriteTrails(); }
#pragma inline_depth(0)
void DestroyOne(CEnginePrimitiveManagerSpriteTrails& manager) { manager.CEnginePrimitiveManagerSpriteTrails::~CEnginePrimitiveManagerSpriteTrails(); }
#pragma inline_depth()
}
