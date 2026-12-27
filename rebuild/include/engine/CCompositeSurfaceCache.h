#ifndef FABLE_ENGINE_CCOMPOSITESURFACECACHE_H
#define FABLE_ENGINE_CCOMPOSITESURFACECACHE_H
// New header (chunk 2018, row 0x00B2D330 CEngineSurfaceCompositionManager::UpdateDiskCacheTexture). RTTI .?AVCCompositeSurfaceCache@@ :
// CManagedTextureOwner : CResource : CIVCountedPointeeBase (rtti_bases.tsv); Ego_r.pdb layout (0x68 retail: the STLport vector makes
// CEngineTextureMorph 0x14): Owner +0x1C, CurrentMorph +0x20, CachedMorph +0x34, MipmapLevel +0x48, GraphicFrame +0x4C, ManagedTexture
// +0x50, BankFileIndex +0x58, LastUsedFrame +0x5C, TimeStamp +0x60 -- the offsets the landed ctor 0x00B2C400, ~CCompositeSurfaceCache
// 0x00B2B910 and ~CEngineSurfaceCompositionManager 0x00B2D1B0 models use. Functions: Ego_r.pdb / FableWin.pdb
// ?GetCurrentMorph@CCompositeSurfaceCache@@QAEAAVCEngineTextureMorph@@XZ (+ the const twin), inline; the composition manager reads and
// writes BankFileIndex / MipmapLevel / TimeStamp in place (0x00B2D412, 0x00B2D944, 0x00B2D94C), so it is a friend here. ManagedTexture
// is not modelled. Needs FABLE_RETAIL_DEF_CLASS_BASE.
#include "rebuild_abi.h"
#include "engine/CManagedTextureOwner.h"
#include "engine/CEngineTextureMorph.h"
#include "engine/CGraphicFrame.h"
#ifdef FABLE_RETAIL_CCOMPOSITESURFACECACHE_RELEASETEXTURE
#include "engine/CManagedTexture.h"
#endif
class CEngineSurfaceCompositionManager;
class CCompositeSurfaceCache : public CManagedTextureOwner {
    friend class CEngineSurfaceCompositionManager;
public:
    CCompositeSurfaceCache(CEngineSurfaceCompositionManager& owner);    // 0x00B2C400
    virtual ~CCompositeSurfaceCache();                                   // 0x00B2B910
    CEngineTextureMorph& GetCurrentMorph() { return CurrentMorph; }
    const CEngineTextureMorph& GetCurrentMorph() const { return CurrentMorph; }
#ifdef FABLE_RETAIL_CCOMPOSITESURFACECACHE_SETCURRENTMORPH
    // B3 opt-in (row 0x00BECBA0 InitialiseCompositeSurfaces): FableWin.pdb ?SetCurrentMorph@CCompositeSurfaceCache@@QAEXABVCEngineTextureMorph@@@Z
    // (0x02D8C5F0: `lea ecx,[this+20h] ; push morph ; call CEngineTextureMorph::operator=`), inline in retail (0x00BECC5B..0x00BECC73).
    void SetCurrentMorph(const CEngineTextureMorph& morph) { CurrentMorph = morph; }
#endif
#ifdef FABLE_RETAIL_CCOMPOSITESURFACECACHE_RELEASETEXTURE
    // Opt-in (rows 0x00B2AFD0 / 0x00B2B120): Ego_r.pdb 009CC090 / FableWin.pdb 02D87A40 ?ReleaseTexture@CCompositeSurfaceCache@@UAEXXZ (slot 10, the
    // override of CManagedTextureOwner's) and ?UpdateResourceSize@CCompositeSurfaceCache@@QAEXXZ (009CBFD0 / 02D87B20; 0x00B2AFD0,
    // same source file: expanded in ReleaseTexture). Declarations only. ManagedTexture gets its type (engine/CManagedTexture.h). No layout change.
    virtual void ReleaseTexture();                                       // 0x00B2B120
    void UpdateResourceSize();                                           // 0x00B2AFD0
#endif
#ifdef FABLE_RETAIL_CCOMPOSITESURFACECACHE_ISMULTIPLETEXTURES
    // Opt-in (account C, 2026-12-26, row 0x00B2D9F0): FableWin.pdb ?IsMultipleTextures@CCompositeSurfaceCache@@QBE_NXZ (0x02D8C620), expanded there. No layout change.
    bool IsMultipleTextures() const { return CurrentMorph.Blends.size() > 1; }
#endif
private:
    CEngineSurfaceCompositionManager* Owner;                 // +0x1C
    CEngineTextureMorph               CurrentMorph;          // +0x20
    CEngineTextureMorph               CachedMorph;           // +0x34
    unsigned long                     MipmapLevel;           // +0x48
    CGraphicFrame                     GraphicFrame;          // +0x4C
#ifdef FABLE_RETAIL_CCOMPOSITESURFACECACHE_RELEASETEXTURE
    CManagedTexture                   ManagedTexture;        // +0x50
#else
    unsigned char                     ManagedTexture[0x8];   // +0x50 CManagedTexture (not modelled)
#endif
    unsigned long                     BankFileIndex;         // +0x58
    unsigned long                     LastUsedFrame;         // +0x5C
    double                            TimeStamp;             // +0x60
};
FABLE_STATIC_ASSERT_AT(34, sizeof(CCompositeSurfaceCache) == 0x68);
#endif // FABLE_ENGINE_CCOMPOSITESURFACECACHE_H
