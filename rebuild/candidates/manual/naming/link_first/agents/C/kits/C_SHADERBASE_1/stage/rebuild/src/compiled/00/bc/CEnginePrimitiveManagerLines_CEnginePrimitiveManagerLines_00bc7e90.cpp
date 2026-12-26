// CEnginePrimitiveManagerLines::CEnginePrimitiveManagerLines -- constructs line manager, registers EnableLines, and acquires VSHADER_TRANSFORM_COL_TEX0; retail00bc7e90 210bytes.
// Leaf: ??0CEnginePrimitiveManagerLines@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z
// Name fix (PLAN3 S2_PMC, Ego_r.pdb / FableWin.pdb): this constructor and its base constructor CEnginePrimitiveManager 0x00BACDB0 take the scene list as
//   `CArray<CEngineScene*>&` (both PDB sets for both); the row passed a stand-in pointer of the same width, so the bytes are unchanged.
// NF46 (round 7): the 0x01436E98 global is NEngineInternal::GPResourceManager (Ego_r.pdb / FableWin.pdb
// ?GPResourceManager@NEngineInternal@@3PAVCEngineResourceManager@@A); vertex shader resource +0x2A28 = CEngineResourceManager::VShaderResources[13]
// (FableWin.pdb inline GetVShaderResource). Shader classes from the shared headers (CShaderResource::GetVertexShader const by value,
// Ego_r.pdb / FableWin.pdb); were a local CEngineData / g_pEngineData stand-in, a CVertexShader model and an explicit
// hidden-result call.
#define FABLE_RETAIL_CSHADERBASE_PROTECTED
#define FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE                // slot 1 of the shader tables is CShaderBase::GetDebugName 0x00987CF0
#define FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS   // the destructors of the bases are implicit and store no class table
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVERTEXSHADER
#include "fable_string.h"
#include "engine/CVertexShader.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CShaderResource.h"
namespace NEngineInternal { extern CEngineResourceManager* GPResourceManager; }   // 0x01436E98
#include "engine/CEnginePrimitiveManagerLines.h"
CEnginePrimitiveManagerLines::CEnginePrimitiveManagerLines(CArray<CEngineScene*>& scenes):CEnginePrimitiveManager(scenes),VertexShader()
{
 { CCharString name("EnableLines",-1); AddEnableConsoleVariable(name); }
 VertexShader = NEngineInternal::GPResourceManager->GetVShaderResource((EShaderBankNo)13)->GetVertexShader("VSHADER_TRANSFORM_COL_TEX0");
}
