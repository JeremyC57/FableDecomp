// Leaf: ?UninitialiseShaders@CEngineResourceManager@@AAEXXZ
// CEngineResourceManagerNative::UninitialiseShaders -- unbind stream/index/textures, close the populated vertex shader resources and their banks. Retail00b3b0c0 complete189bytes+3int3. Shared CEngineResourceManager/CShaderDataBank differ materially: donor bank1a8/resourcesc versus nativebank128/resources8, nativeVShaderBanks960/resources29c0 versusdonora94/38f4. Localnativeview required. Shared CRenderManagerCore direct exact fields. COM slots65 SetTexture,100 SetStreamSource,104 SetIndices; no virtual COM destructor. ResourceCloseShaderBank00a5d750; bankClose virtualslot5=00a62110 genuine inheriteddtor slot0.
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_DTOR_DECL
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CSHADERCONSTANTRANGE_IMPLICIT_COPY
#define FABLE_RETAIL_CENGINEVSCONSTANTLAYOUT_BASES
#define FABLE_RETAIL_C3DANIMATIONMANAGER_IMPLICIT_DTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_WRAPPER_EXPANSION_PASS27
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_VT_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CENGINERESOURCEMANAGER_CTOR
#define FABLE_RETAIL_CENGINERESOURCEMANAGER_STIPPLE
#define FABLE_RETAIL_CENGINERESOURCEMANAGER_EXTERNALTEXTURES
#define FABLE_RETAIL_VT_CMESHDATABANK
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
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_C2DEXTENTSI_INITIALISE
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY
#define FABLE_RETAIL_CSURFACE_FORCEINLINE_DTOR
#define FABLE_RETAIL_CSURFACE_CLEARCOLOUR
#define FABLE_RETAIL_CTEXTUREMANAGER_INITIALISE
#define FABLE_RETAIL_CTEXTUREMANAGER_ALLOCATETEXTURE
#define FABLE_RETAIL_CGRAPHICDATABANK_TEXTUREMANAGERACCESS
#define FABLE_RETAIL_CGRAPHICDATABANK_LOADGRAPHICFRAME
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C4DVECTOR
#define FABLE_RETAIL_CBANKFILEMANAGER
#define FABLE_RETAIL_CBANKFILEMANAGER_HEADERPATHS
#define FABLE_RETAIL_CBANKFILEMANAGER_ISUSINGRETAILBANKS
#define FABLE_RETAIL_CAFILE_CONVERTDIRECTORYANDFILENAMETOPATH
#define FABLE_RETAIL_CENGINE_PEEKVIDEOOPTIONSDEF
#define FABLE_RETAIL_CENGINEVIDEOOPTIONSDEF_HIRESTEXTUREMEMORY
#define FABLE_RETAIL_CENGINERESOURCEMANAGER_UNINITIALISESHADERS
#define FABLE_RETAIL_VT_CSHADERDATABANK
#include "fable_string.h"
#include "engine/CBaseClass.h"
#include "engine/CArray.h"
#include "engine/CCountedPointer.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CRenderManager.h"
#include "engine/CEngineInit.h"
#include "engine/CEngineMemoryInit.h"
#include "engine/CMeshDataBank.h"
#include "engine/CGraphicDataBank.h"
#include "engine/CTextureManager.h"
#include "engine/CTexture.h"
#include "engine/CSurface.h"
#include "engine/CPixelFormat.h"
#include "engine/C2DExtentsI.h"
#include "engine/CRGBColour.h"
#include "engine/C4DVector.h"
#include "engine/CShaderRenderManager.h"
#include "engine/CShaderResource.h"
#include "engine/CDisplayManager.h"
#include "engine/CEngine.h"
#include "engine/CEngineVideoOptionsDef.h"
#include "engine/CAFile.h"
#include "fable_retail_banks.h"
namespace NEngineInternal { extern CShaderRenderManager* GPShaderRenderManager; }    // 0x01436E14
namespace NEngineInternal { extern CRenderManager* GPRenderManager; }   // 0x01436E18

static FABLE_FORCEINLINE void UnbindBuffersAndTextures(CRenderManagerCore* core)
{
    IDirect3DDevice9*& device = core->PD3DDevice;
    device->SetStreamSource(0, 0, 0, 0);
    device->SetIndices(0);
    for (long stage = 0; stage < core->TextureStagesInUse; ++stage) {
        if (core->CurrentlySelectedTextures[stage]) {
            core->CurrentlySelectedTextures[stage] = 0;
            device->SetTexture(stage, 0);
        }
    }
    core->TextureStagesInUse = 0;
}

void CEngineResourceManager::UninitialiseShaders()
{
    UnbindBuffersAndTextures(NEngineInternal::GPRenderManager);
    for (long i = 0; i < 27; ++i) {
        if (!VShaderResources[i].IsNull()) {
            VShaderResources[i]->CloseShaderBank();
            VShaderBanks[i].Close();
        }
    }
}
