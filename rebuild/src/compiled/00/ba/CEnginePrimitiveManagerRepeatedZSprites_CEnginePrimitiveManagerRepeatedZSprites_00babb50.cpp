// CEnginePrimitiveManagerRepeatedZSprites::CEnginePrimitiveManagerRepeatedZSprites(CArray<CEngineScene*>& scenes) -- constructs the repeated z-sprite manager: looks up its vertex shader and its two pixel shaders by name, registers the EnableZSprites switch, builds the quad buffers, then allocates the dynamic texture page, the 256x256 billboard texture and z-buffer surface and sets the stipple / control-point defaults
// Leaf: ??0CEnginePrimitiveManagerRepeatedZSprites@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z
// Name fix (PLAN3 S2_PMC, Ego_r.pdb / FableWin.pdb): this constructor and its base constructor CEnginePrimitiveManagerOcclusionBase 0x00B90270 take the scene list as
//   `CArray<CEngineScene*>&` (both PDB sets for both); the row passed a stand-in pointer of the same width, so the bytes are unchanged.
// Naming wave 25: CPixelFormat::Initialise 0x009E3830 is ?Initialise@CPixelFormat@@QAEXW4_D3DFORMAT@@@Z (Ego_r.pdb; no constructor:
//   the body returns nothing), the format a _D3DFORMAT; a CPixelFormat built from a format is the inline constructor calling it.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BABB50, length 770 bytes (`ret 4`, no EH frame).
// Label correction: catalogued "CEnginePrimitiveManager2DSprites" (propagated); the vtable store 0x012A5314 is
//   CEnginePrimitiveManagerRepeatedZSprites (rtti-vtables.tsv: slot 1 CreateInternalPrimitive 0x00BAA820) and it calls BuildBuffers 0x00BAA6A0.
// Callees: CEnginePrimitiveManagerOcclusionBase::CEnginePrimitiveManagerOcclusionBase @ 0x00B90270, CVertexShader::CVertexShader
//   @ 0x00A62FB0, CPixelShader::CPixelShader @ 0x00A5EC00, CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0 (vertex buffer root), CIndexBuffer::CIndexBuffer
//   @ 0x00AC1EC0, CCharString(const char*, long) @ 0x0099EBF0 / ~CCharString @ 0x0099EAE0, CShaderResource::GetVertexShader @ 0x00A5D5F0 /
//   GetPixelShader @ 0x00A5D720, CEnginePrimitiveManager::AddEnableConsoleVariable @ 0x00BACD80, BuildBuffers @ 0x00BAA6A0,
//   CGPUScratchBufferTextureManager AllocateMemoryPage @ 0x00F37660 / AllocateTexture @ 0x00F37440 / AllocateDepthBufferSurface @ 0x00F37390,
//   CPixelFormat::Initialise @ 0x009E3790 and CPixelFormat(D3DFORMAT) @ 0x009E3830.
// Layout: engine/CEnginePrimitiveManagerRepeatedZSprites.h names the members, but retail's PrimitiveSortList is a 12-byte
//   vector (PDB CArray 16), so every member after +0x80 sits 4 lower (BillboardTexture +0x8C, handles +0xA4/+0xA8/+0xAC,
//   NonStippleAlphaFactor +0xB0 ... CurrentRenderedMesh +0xC0): the class is restated locally (shader models as the landed 0x00BAD040).
// Shape: the shader lookups as the 2D sprite constructor (implicit CCharString temporaries); the pixel resource is read once into a
//   named local ahead of both pixel lookups; the vertex buffer's constructor is inline (CBase root, compression params in the
//   base, then the vtable store before the PVertexBuffer / Stride body stores of the derived constructor); the sort list is a real
//   STLport vector (_Vector_base + _STLP_alloc_proxy over an allocator temporary) so its three zero stores interleave with the first
//   CCharString pushes; the two 256x256 sizes are C2DCoordI TEMPORARIES passed by const reference (they share the shader-temporary
//   frame slot: sub esp,10h; named locals grow the frame to 0x18/0x20).
// NF46 (round 7): the 0x01436E98 global is NEngineInternal::GPResourceManager (Ego_r.pdb / FableWin.pdb
// ?GPResourceManager@NEngineInternal@@3PAVCEngineResourceManager@@A); the vertex shader resources are
// CEngineResourceManager::VShaderResources[bank] (retail +0x29C0 + 8*bank, FableWin.pdb inline GetVShaderResource) and the pixel one
// ShaderResourcePixel (+0x2A98, GetPShaderResource). Shader classes from the shared headers (CShaderResource::GetVertexShader /
// GetPixelShader const, Ego_r.pdb / FableWin.pdb); were a local CEngineData / g_pEngineData stand-in and local shader models.
// NF46: the +0x3190 scratch manager is GetGPUScratchBufferTextureManager() (engine/CGPUScratchBufferTextureManager.h, opt-in _TEXTURES and the
//   overlay opt-in _ALLOCATEDEPTHBUFFERSURFACE; Ego_r.pdb spellings AllocteMemoryPage (sic) / AllocateTexture / AllocateDepthBufferSurface taking
//   C2DExtentsI / CPixelFormat by reference, ESurfaceMultisampleType); the local CPixelFormat / C2DCoordI / _D3DFORMAT moved to
//   engine/CPixelFormat.h (FABLE_RETAIL_CPIXELFORMAT: the 8,8,8,8 format is the header's no -1 store constructor), C2DExtentsI.h, Direct3D9Types.h.
#define FABLE_RETAIL_CSHADERBASE_PROTECTED
#define FABLE_RETAIL_CVERTEXBUFFERBASE_CTOR_FULL   // the copy of the base constructor in this object equals its home 0x009E27E0
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_CVERTEXSHADER_DTOR_LOCAL_COPY
#define FABLE_RETAIL_CPIXELSHADER_DTOR_LOCAL_COPY
#define FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE
#define FABLE_RETAIL_CVERTEXBUFFERWIN32
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CINDEXBUFFER
#define FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_IMPLICIT_DTOR
#define FABLE_RETAIL_VT_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_MEMBERS
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_TEXTURES
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_ALLOCATEDEPTHBUFFERSURFACE
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CShaderResource.h"
#include "engine/CPixelFormat.h"
#include "engine/C2DExtentsI.h"
#include "engine/CGPUScratchBufferTextureManager.h"
#include "engine/CEnginePrimitiveManagerRepeatedZSprites.h"

namespace NEngineInternal { extern CEngineResourceManager* GPResourceManager; }   // 0x01436E98

CEnginePrimitiveManagerRepeatedZSprites::CEnginePrimitiveManagerRepeatedZSprites(CArray<CEngineScene*>& scenes)
    : CEnginePrimitiveManagerOcclusionBase(scenes)
{
    VertexShader = NEngineInternal::GPResourceManager->GetVShaderResource((EShaderBankNo)17)->GetVertexShader("VSHADER_ZSPRITE");
    const CShaderResource* pixelResource = NEngineInternal::GPResourceManager->GetPShaderResource();
    PixelShader = pixelResource->GetPixelShader("PSHADER_ZSPRITE");
    PixelShaderNoStipple = pixelResource->GetPixelShader("PSHADER_ZSPRITE_NO_STIPPLE");
    AddEnableConsoleVariable("EnableZSprites");
    BuildBuffers();
    CGPUScratchBufferTextureManager* textures = &NEngineInternal::GPResourceManager->GetGPUScratchBufferTextureManager();
    DynamicTexturePageHandle = textures->AllocteMemoryPage(0, true);
    CPixelFormat format(8, 8, 8, 8);
    BillboardTextureHandle = textures->AllocateTexture(DynamicTexturePageHandle, C2DExtentsI(256, 256), 1, format, 1, false);
    BillboardTexture.Texture = 0;
    BillboardTexture.ZBuffer = 0;
    CPixelFormat depthFormat(D3DFMT_D24S8);
    ZBufferTextureHandle = textures->AllocateDepthBufferSurface(DynamicTexturePageHandle, C2DExtentsI(256, 256), depthFormat, SURFACE_MULTISAMPLE_NONE);
    CurrentRenderedMesh = 0;
    NonStippleAlphaFactor = 1.2f;
    EnableZSpriteAlpha = true;
    VerticalControlPointWeightingFactor = 5.0f;
    ControlPointWeightingPower = 1.0f;
}
