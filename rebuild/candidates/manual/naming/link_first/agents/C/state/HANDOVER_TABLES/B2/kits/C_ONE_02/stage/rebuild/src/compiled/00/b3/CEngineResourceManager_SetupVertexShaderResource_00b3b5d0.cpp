// CEngineResourceManager::SetupVertexShaderResource opens a vertex bank, replaces its
// Leaf: ?SetupVertexShaderResource@CEngineResourceManager@@AAEXW4EShaderBankNo@@ABVCCharString@@PBU_D3DVERTEXELEMENT9@@W4EVertexType@@@Z
// counted shader resource, then binds the bank, declaration and format. Retail
// 00B3B5D0, 242 bytes. The manager uses banks at +0x960 (stride 0x128) and counted
// Text: the shared headers, as in the landed overload 0x00B3B6D0 of the same function.
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CENGINERESOURCEMANAGER_CTOR
#define FABLE_RETAIL_CENGINERESOURCEMANAGER_STIPPLE
#define FABLE_RETAIL_CENGINERESOURCEMANAGER_EXTERNALTEXTURES
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CMESHDATABANK_CTOR
#define FABLE_RETAIL_CMESHDATABANK_TEXTUREBANK
#define FABLE_RETAIL_CBANKFILEASYNC_SETLOADINGMEMORY
#define FABLE_RETAIL_CSHADERDATABANK_CTOR
#define FABLE_RETAIL_CVERTEXSHADERCONSTANTLAYOUT
#define FABLE_RETAIL_CENGINEVSCONSTANTLAYOUTBASIC
#define FABLE_RETAIL_CENGINEVSCONSTANTLAYOUTLIGHTS
#define FABLE_RETAIL_CENGINEVSCONSTANTLAYOUTLIGHTSBONES
#define FABLE_RETAIL_CENGINEVSCONSTANTLAYOUTREPEATEDMESH
#define FABLE_RETAIL_CENGINEVSCONSTANTLAYOUTPARTICLES
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_CTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CTEXTURE_SIZED
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C4DVECTOR
#include "fable_string.h"
#include "engine/CBaseClass.h"
#include "engine/CArray.h"
#include "engine/CCountedPointer.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CShaderRenderManager.h"
#include "engine/CShaderResource.h"
namespace NEngineInternal { extern CShaderRenderManager* GPShaderRenderManager; }   // 0x01436E14

void CEngineResourceManager::SetupVertexShaderResource(EShaderBankNo bank, const CCharString& name, const _D3DVERTEXELEMENT9* declaration, EVertexType format)
{
    CShaderDataBank* shaderBank = &VShaderBanks[bank];
    shaderBank->OpenReadOnly(name, 0x48);
    VShaderResources[bank] = NEngineInternal::GPShaderRenderManager->CreateResource();
    VShaderResources[bank]->OpenShaderBank(shaderBank);
    VShaderResources[bank]->SetVertexShaderDeclaration(declaration);
    VShaderResources[bank]->SetVertexFormat(format);
}
