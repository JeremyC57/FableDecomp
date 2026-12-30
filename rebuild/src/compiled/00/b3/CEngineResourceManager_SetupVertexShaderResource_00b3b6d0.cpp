// CEngineResourceManager::SetupVertexShaderResource(EShaderBankNo bank, const CCharString& name, const CVertexShaderInput& input) -- open one vertex shader bank, make a new shader resource for it and give the resource the bank and the vertex shader input
// Leaf: ?SetupVertexShaderResource@CEngineResourceManager@@AAEXW4EShaderBankNo@@ABVCCharString@@ABVCVertexShaderInput@@@Z
// Name: Ego_r.pdb and FableWin.pdb, private.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B3B6D0, 225 bytes.
// Callees: CBankFile::OpenReadOnly (slot 1), CShaderRenderManager::CreateResource 0x0098B860, CShaderResource::OpenShaderBank 0x00A5D7C0,
//   SetVertexShaderInput 0x00A5D8B0.
// Layout: engine/CEngineResourceManager.h with its members typed: VShaderBanks +0x960 (0x128 each), VShaderResources +0x29C0.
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

void CEngineResourceManager::SetupVertexShaderResource(EShaderBankNo bank, const CCharString& name, const CVertexShaderInput& input)
{
    CShaderDataBank* shaderBank = &VShaderBanks[bank];
    shaderBank->OpenReadOnly(name, 0x48);
    VShaderResources[bank] = NEngineInternal::GPShaderRenderManager->CreateResource();
    VShaderResources[bank]->OpenShaderBank(shaderBank);
    VShaderResources[bank]->SetVertexShaderInput(input);
}
