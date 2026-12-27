// Virtual functions as in both PDBs and in the retail table (slot addresses beside them); off by default.
#ifdef FABLE_RETAIL_VT_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES
#ifndef FABLE_RETAIL_PASS22_RENDERUTIL_COMPLETE_ORIGINAL_DECLARATION
#define FABLE_RETAIL_PASS22_RENDERUTIL_COMPLETE_ORIGINAL_DECLARATION
#endif
#ifndef FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#endif
#ifndef FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_CLASS
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_CLASS
#endif
#undef FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_TYPED_PASS26
#endif
#ifndef FABLE_ENGINE_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_H
#define FABLE_ENGINE_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_H
#if defined(FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_UPDATEREPEATEDZSPRITE) || defined(FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_ADDREPEATEDZSPRITE)
class CEnginePrimitiveHandle;
namespace NEnginePrimitiveManagerRepeatedZSprites { struct CAddPrimitiveDesc; }
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_TYPED_PASS26
// Overlay opt-in (row 0x00BAA870 RenderFromSortList): the class on its retail base CEnginePrimitiveManagerOcclusionBase (0x20 bytes;
// needs FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS) with the members typed at the generated offsets, and CEngineBillboard (Ego_r.pdb,
// 24 bytes: Texture, ZBuffer, Offset, Scale; no header of its own). Private ?RenderFromSortList@...@@AAEXAAVCEngineInternalPrimitiveRepeatedZSprite@@@Z.
#ifdef FABLE_RETAIL_REPEATED_ZSPRITE_SORT_LIST_PASS32
#include "engine/CArray.h"
#endif
#include "engine/CEnginePrimitiveManagerOcclusionBase.h"
#include "engine/CPixelShader.h"
#include "engine/CVertexBufferWin32.h"
#include "engine/CIndexBuffer.h"
#include "engine/C3DVector.h"
class C3DMeshInfo;
class CSurface;
class CTexture;
class CEngineInternalPrimitiveRepeatedZSprite;
class CEngineBillboard {
public:
    CTexture*     Texture;                                   // +0x00
    CSurface*     ZBuffer;                                   // +0x04
    C3DVector     Offset;                                    // +0x08
    float         Scale;                                     // +0x14
};
class CEnginePrimitiveManagerRepeatedZSprites : public CEnginePrimitiveManagerOcclusionBase {
private:
    void RenderFromSortList(CEngineInternalPrimitiveRepeatedZSprite& sprite);   // 0x00BAA870
#ifdef FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_BUILDBUFFERS
    // P4A_C7H opt-in (row 0x00BAA6A0): Ego_r.pdb + FableWin.pdb ?BuildBuffers@CEnginePrimitiveManagerRepeatedZSprites@@AAEXXZ. Declaration only.
    void BuildBuffers();                                                         // 0x00BAA6A0
#endif
public:
#ifdef FABLE_RETAIL_REPEATED_ZSPRITE_SORT_LIST_PASS32
    virtual void RenderNonsortedPrimitives();
#endif
    CVertexShader      VertexShader;                         // +0x20
    CPixelShader       PixelShader;                          // +0x28
    CPixelShader       PixelShaderNoStipple;                 // +0x30
    CVertexBufferWin32 VertexBuffer;                         // +0x38
    CIndexBuffer       IndexBuffer;                          // +0x6c
#ifdef FABLE_RETAIL_REPEATED_ZSPRITE_SORT_LIST_PASS32
    CArray<CEngineInternalPrimitiveRepeatedZSprite*> PrimitiveSortList; // +0x80, Ego_r and FableWin
#else
    unsigned char      PrimitiveSortList[0xc];               // +0x80 CArray<CEngineInternalPrimitiveRepeatedZSprite*> (retail STLport vector)
#endif
    CEngineBillboard   BillboardTexture;                     // +0x8c
    long          BillboardTextureHandle;                    // +0xa4
    long          ZBufferTextureHandle;                      // +0xa8
    long          DynamicTexturePageHandle;                  // +0xac
    float         NonStippleAlphaFactor;                     // +0xb0
    bool          EnableZSpriteAlpha;                        // +0xb4
    float         VerticalControlPointWeightingFactor;       // +0xb8
    float         ControlPointWeightingPower;                // +0xbc
    C3DMeshInfo*  CurrentRenderedMesh;                       // +0xc0
};
FABLE_STATIC_ASSERT_AT(43, sizeof(CEnginePrimitiveManagerRepeatedZSprites) == 0xc4);
#else
#ifdef FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_CLASS
// Retail opt-in (wfE7, row 0x00B33B50 CEnginePrimitiveRenderer::CEnginePrimitiveRenderer): the polymorphic retail class, RTTI CEnginePrimitiveManagerRepeatedZSprites :
// CEnginePrimitiveManagerOcclusionBase (ghidra_out/rtti_bases.tsv), sizeof 0xc4 (the ctor's `new` size); Ego_r.pdb / FableWin.pdb ??0CEnginePrimitiveManagerRepeatedZSprites ctor (retail 0x00BABB50, called by the CEnginePrimitiveRenderer ctor); the three CEnginePrimitiveManager
// pure-virtual overrides (Ego_r.pdb names). Members opaque. Needs the polymorphic bases (FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS).
#include "engine/CEnginePrimitiveManagerOcclusionBase.h"
#include "engine/CArray.h"
class CEngineScene;
#ifdef FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_MEMBERS
#include "engine/CPixelShader.h"
#include "engine/CVertexBufferWin32.h"
#include "engine/CIndexBuffer.h"
#include "engine/C3DVector.h"
class C3DMeshInfo;
class CSurface;
class CTexture;
class CEngineInternalPrimitiveRepeatedZSprite;
class CEngineBillboard {                                     // as in the TYPED_PASS26 branch above
public:
    CTexture*     Texture;                                   // +0x00
    CSurface*     ZBuffer;                                   // +0x04
    C3DVector     Offset;                                    // +0x08
    float         Scale;                                     // +0x14
};
#endif
#ifdef FABLE_RETAIL_VT_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES
class CEngineInternalPrimitiveBase;
class CEnginePrimitiveTypeList;
class CEngineSubPrimitiveBase;
class CEngineSubPrimitiveChain;
#include "engine/EEnginePrimitiveType.h"
enum EEngineRenderLayer;
enum ERenderPassType;
enum ERendered;
#endif
class CEnginePrimitiveManagerRepeatedZSprites : public CEnginePrimitiveManagerOcclusionBase {
#ifdef FABLE_RETAIL_VT_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES
private:
    virtual void FrameEnd();                                                                                                 // slot 4 0x00BAC320
public:
    virtual void RenderSubPrimitive(CEngineSubPrimitiveBase&, ERenderPassType);                                              // slot 5 0x00BAA4D0
    virtual void RenderNonsortedPrimitives();                                                                                // slot 11 0x00BAC0F0
private:
#endif
public:
    CEnginePrimitiveManagerRepeatedZSprites(CArray<CEngineScene*>& scenes);   // 0x00BABB50
    virtual ~CEnginePrimitiveManagerRepeatedZSprites();
    virtual CEngineInternalPrimitiveBase* CreateInternalPrimitive(EEnginePrimitiveType type);
    virtual void GetSupportedTypes(CEnginePrimitiveTypeList& types) const;
    virtual ERendered RenderPrimitive(CEngineInternalPrimitiveBase& prim, EEngineRenderLayer layer, CEngineSubPrimitiveChain& chain);
#ifdef FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_ADDREPEATEDZSPRITE
    // Opt-in (row 0x00BABA70): both functions public in Ego_r.pdb and FableWin.pdb. Declarations only, no layout change.
    CEnginePrimitiveHandle AddRepeatedZSprite(const NEnginePrimitiveManagerRepeatedZSprites::CAddPrimitiveDesc& desc);   // 0x00BABA70
    void UpdateRepeatedZSprite(const CEnginePrimitiveHandle& handle, const NEnginePrimitiveManagerRepeatedZSprites::CAddPrimitiveDesc& desc);   // 0x00BAA780
#endif
private:
#ifdef FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_MEMBERS
    // Opt-in (row 0x00BABB50): the members of the generated layout below with their types of Ego_r.pdb, and the private BuildBuffers (both PDBs).
    void BuildBuffers();                                     // 0x00BAA6A0
    CVertexShader      VertexShader;                         // +0x20
    CPixelShader       PixelShader;                          // +0x28
    CPixelShader       PixelShaderNoStipple;                 // +0x30
    CVertexBufferWin32 VertexBuffer;                         // +0x38
    CIndexBuffer       IndexBuffer;                          // +0x6c
    CArray<CEngineInternalPrimitiveRepeatedZSprite*> PrimitiveSortList; // +0x80
    CEngineBillboard   BillboardTexture;                     // +0x8c
    long               BillboardTextureHandle;               // +0xa4
    long               ZBufferTextureHandle;                 // +0xa8
    long               DynamicTexturePageHandle;             // +0xac
    float              NonStippleAlphaFactor;                // +0xb0
    bool               EnableZSpriteAlpha;                   // +0xb4
    float              VerticalControlPointWeightingFactor;  // +0xb8
    float              ControlPointWeightingPower;           // +0xbc
    C3DMeshInfo*       CurrentRenderedMesh;                  // +0xc0
#else
    unsigned char Unmodeled_0x20[0xc4 - 0x20];
#endif
};
FABLE_STATIC_ASSERT_AT(20, sizeof(CEnginePrimitiveManagerRepeatedZSprites) == 0xc4);
#else
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CEnginePrimitiveManagerRepeatedZSprites = 0xc8.
// Container layout: retail STLport 4.6 (list 4, vector/map/set/string/CArray 0xc, deque 0x28, CVectorMap 0x10, bases from Fable.exe RTTI): sizeof CEnginePrimitiveManagerRepeatedZSprites = 0xc4.
// Retail evidence: 0 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

class C3DMeshInfo;
class CSurface;
class CTexture;

#pragma pack(push, 1)
class CEnginePrimitiveManagerRepeatedZSprites {
public:
#ifdef FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_VIRTUAL_DTOR
    // Retail opt-in (agentFAM10, 2026-11-12, row 0x00B36090 CCountedPointer<CEnginePrimitiveManagerRepeatedZSprites>::DeleteData): the vptr as the class's own -- vtable
    // slot 0 is the scalar deleting destructor (the deleter's `test ecx,ecx; je; mov eax,[ecx]; push 1; call [eax]`). Same layout.
    virtual ~CEnginePrimitiveManagerRepeatedZSprites();
#else
    void*         __vftable;                                 // +0x00 vptr, or first dword of a flattened base subobject
#endif
    unsigned char _pad_0x04[0x4];                            // +0x04
    unsigned char _pad_0x08[0x4];                            // +0x08
    unsigned char _pad_0x0c[0x4];                            // +0x0c
    unsigned char _pad_0x10[0x4];                            // +0x10
    unsigned char _pad_0x14[0x4];                            // +0x14
    unsigned char _pad_0x18[0x4];                            // +0x18
    unsigned char _pad_0x1c[0x4];                            // +0x1c
    unsigned char VertexShader[0x8];                         // +0x20 CVertexShader
    unsigned char PixelShader[0x8];                          // +0x28 CPixelShader
    unsigned char PixelShaderNoStipple[0x8];                 // +0x30 CPixelShader
    unsigned char VertexBuffer[0x34];                        // +0x38 CVertexBufferWin32
    unsigned char IndexBuffer[0x14];                         // +0x6c CIndexBuffer
    unsigned char PrimitiveSortList[0xc];                    // +0x80 CArray<CEngineInternalPrimitiveRepeatedZSprite_*>
    unsigned char BillboardTexture[0x18];                    // +0x8c CEngineBillboard
    long          BillboardTextureHandle;                    // +0xa4
    long          ZBufferTextureHandle;                      // +0xa8
    long          DynamicTexturePageHandle;                  // +0xac
    float         NonStippleAlphaFactor;                     // +0xb0
    bool          EnableZSpriteAlpha;                        // +0xb4
    unsigned char _pad_0xb5[0x3];                            // +0xb5
    float         VerticalControlPointWeightingFactor;       // +0xb8
    float         ControlPointWeightingPower;                // +0xbc
#ifdef FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_UPDATEREPEATEDZSPRITE
    // Opt-in (LF3 link-first, 2026-12-19, row 0x00B32000 CEnginePrimitiveRenderer::UpdateRepeatedZSprite, its tail-jump target):
    // Ego_r.pdb + FableWin.pdb ?UpdateRepeatedZSprite@CEnginePrimitiveManagerRepeatedZSprites@@QAEXABVCEnginePrimitiveHandle@@ABUCAddPrimitiveDesc@NEnginePrimitiveManagerRepeatedZSprites@@@Z
    // (public, retail 0x00BAA780). Declaration only: no layout change.
    void UpdateRepeatedZSprite(const CEnginePrimitiveHandle& handle,
                               const NEnginePrimitiveManagerRepeatedZSprites::CAddPrimitiveDesc& desc);     // 0x00BAA780
#endif
    C3DMeshInfo*  CurrentRenderedMesh;                       // +0xc0
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(52, sizeof(CEnginePrimitiveManagerRepeatedZSprites) == 0xc4);
#ifndef FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_VIRTUAL_DTOR
FABLE_STATIC_ASSERT_AT(54, offsetof(CEnginePrimitiveManagerRepeatedZSprites, __vftable) == 0x0);
#endif
FABLE_STATIC_ASSERT_AT(56, offsetof(CEnginePrimitiveManagerRepeatedZSprites, VertexShader) == 0x20);
FABLE_STATIC_ASSERT_AT(57, offsetof(CEnginePrimitiveManagerRepeatedZSprites, PixelShader) == 0x28);
FABLE_STATIC_ASSERT_AT(58, offsetof(CEnginePrimitiveManagerRepeatedZSprites, PixelShaderNoStipple) == 0x30);
FABLE_STATIC_ASSERT_AT(59, offsetof(CEnginePrimitiveManagerRepeatedZSprites, VertexBuffer) == 0x38);
FABLE_STATIC_ASSERT_AT(60, offsetof(CEnginePrimitiveManagerRepeatedZSprites, IndexBuffer) == 0x6c);
FABLE_STATIC_ASSERT_AT(61, offsetof(CEnginePrimitiveManagerRepeatedZSprites, PrimitiveSortList) == 0x80);
FABLE_STATIC_ASSERT_AT(62, offsetof(CEnginePrimitiveManagerRepeatedZSprites, BillboardTexture) == 0x8c);
FABLE_STATIC_ASSERT_AT(63, offsetof(CEnginePrimitiveManagerRepeatedZSprites, BillboardTextureHandle) == 0xa4);
FABLE_STATIC_ASSERT_AT(64, offsetof(CEnginePrimitiveManagerRepeatedZSprites, ZBufferTextureHandle) == 0xa8);
FABLE_STATIC_ASSERT_AT(65, offsetof(CEnginePrimitiveManagerRepeatedZSprites, DynamicTexturePageHandle) == 0xac);
FABLE_STATIC_ASSERT_AT(66, offsetof(CEnginePrimitiveManagerRepeatedZSprites, NonStippleAlphaFactor) == 0xb0);
FABLE_STATIC_ASSERT_AT(67, offsetof(CEnginePrimitiveManagerRepeatedZSprites, EnableZSpriteAlpha) == 0xb4);
FABLE_STATIC_ASSERT_AT(68, offsetof(CEnginePrimitiveManagerRepeatedZSprites, VerticalControlPointWeightingFactor) == 0xb8);
FABLE_STATIC_ASSERT_AT(69, offsetof(CEnginePrimitiveManagerRepeatedZSprites, ControlPointWeightingPower) == 0xbc);
FABLE_STATIC_ASSERT_AT(70, offsetof(CEnginePrimitiveManagerRepeatedZSprites, CurrentRenderedMesh) == 0xc0);

#endif // FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_CLASS
#endif
#endif // FABLE_ENGINE_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_H
