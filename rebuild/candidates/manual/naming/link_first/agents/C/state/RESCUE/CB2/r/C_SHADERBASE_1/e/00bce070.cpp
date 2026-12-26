// CEnginePrimitiveManagerFlareSprites::CEnginePrimitiveManagerFlareSprites(CArray<CEngineScene*>& scenes) -- run the base constructor, make the empty map of vertex buffers, take the
// vertex shader VSHADER_STATIC_UNLIT and set the fade-in speed to 0.75
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BCE070, 232 bytes. Name: Ego_r.pdb and FableWin.pdb. Class table 0x012A6C18; the destructor is 0x00BCE160.
// Callees: CEnginePrimitiveManagerSprites 0x00BACF70, malloc 0x00BFEA0E (the header node of the map), CVertexShader 0x00A62FB0, CCharString 0x0099EBF0 / 0x0099EAE0,
//   CShaderResource::GetVertexShader 0x00A5D5F0.
// Leaf: ??0CEnginePrimitiveManagerFlareSprites@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z
// NF46 (round 7): the 0x01436E98 global is NEngineInternal::GPResourceManager (Ego_r.pdb / FableWin.pdb
// ?GPResourceManager@NEngineInternal@@3PAVCEngineResourceManager@@A); vertex shader resource +0x29C0 = CEngineResourceManager::VShaderResources[0]
// (FableWin.pdb inline GetVShaderResource). Shader classes from the shared headers (CShaderResource::GetVertexShader const by value,
// Ego_r.pdb / FableWin.pdb); were a local CEngineData / g_pEngineData stand-in, a CVertexShader model and an explicit
// hidden-result call.
#define FABLE_RETAIL_CSHADERBASE_PROTECTED
#define FABLE_RETAIL_VT_CENGINEPRIMITIVEMANAGERFLARESPRITES
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERFLARESPRITES_TYPED_MEMBERS
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERFLARESPRITES_TYPED_MEMBERS_CTOR
#define FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS   // the destructors of the bases are implicit and store no class table
#define FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE                // slot 1 of the shader tables is CShaderBase::GetDebugName 0x00987CF0
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY              // _M_erase is row 0x00BCE4B0
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVERTEXSHADER
#include "fable_string.h"
#include "engine/CVertexShader.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CShaderResource.h"
namespace NEngineInternal { extern CEngineResourceManager* GPResourceManager; }   // 0x01436E98

#include "engine/CEnginePrimitiveManagerFlareSprites.h"

CEnginePrimitiveManagerFlareSprites::CEnginePrimitiveManagerFlareSprites(CArray<CEngineScene*>& scenes)
    : CEnginePrimitiveManagerSprites(scenes)
{
    VertexShaderFlareTest = NEngineInternal::GPResourceManager->GetVShaderResource((EShaderBankNo)0)->GetVertexShader("VSHADER_STATIC_UNLIT");
    FadeInSpeed = 0.75f;
}
