// public: virtual __thiscall CEngineResourceManager::~CEngineResourceManager(void)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B3B8E0.
// CEngineResourceManager::~CEngineResourceManager() -- unregister the async-loading callback, uninitialise the shaders, close the pixel shader bank and (outside retail-bank mode) the engine mesh bank, unregister the VS constant layouts, then destroy every member in reverse order
// Leaf: ??1CEngineResourceManager@@UAE@XZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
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
extern "C" void* __cdecl malloc(unsigned int size);         // 0x00BFEA0E
extern "C" void __cdecl free(void* block);                  // 0x00BFEA14
#define FABLE_RETAIL_CENGINERESOURCEMANAGER_UNINITIALISESHADERS
#include "fable_string.h"
#include "engine/CBaseClass.h"
#include "engine/CArray.h"
#include "engine/CCountedPointer.h"
#include "engine/CEngineResourceManager.h"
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
class CAsyncLoadingMemoryPool { public:
    static void __fastcall RemoveLoadingCallback(CAsyncLoadingProcessCallback* callback);   // 0x00A14930
};

CEngineResourceManager::~CEngineResourceManager()
{
    CAsyncLoadingMemoryPool::RemoveLoadingCallback(this);
    UninitialiseShaders();
    ShaderResourcePixel->CloseShaderBank();
    CShaderDataBank* pixelBank = &ShaderBankPixel;
    pixelBank->Close();
    if (!NBankFileManager::GBankFileManager.IsUsingRetailBanks()) {
        CMeshDataBank* engineBank = &EngineMeshBank;
        engineBank->Close();
    }
    NEngineInternal::GPShaderRenderManager->UnregisterVertexShaderConstantLayouts();
}
