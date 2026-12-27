// CCompositeSurfaceCache::CCompositeSurfaceCache(CEngineSurfaceCompositionManager& owner) -- a resource-list entry for one composited surface: owner, empty current/cached morphs, null graphic frame and managed texture, zero bank index and last-used frame
// Leaf: ??0CCompositeSurfaceCache@@QAE@AAVCEngineSurfaceCompositionManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B2C400, 91 bytes, thiscall, `ret 4`, returns this.
// Identity (proven): Ego_r.pdb ??0CCompositeSurfaceCache@@QAE@AAVCEngineSurfaceCompositionManager@@@Z; stores vtable
//   0x012A116C after CResource::CResource() 0x009FBEC0; the member at +0x50 stores vtable 0x0129C880
//   (RTTI .?AVCManagedTexture@@ : CBaseClass) after CBaseClass::CBaseClass() 0x0099A2D0.
// Layout (retail, 12-byte STLport vector, so each CEngineTextureMorph is 0x14 not the PDB 0x18): CResource 0x1C,
//   Owner +0x1C, CurrentMorph +0x20, CachedMorph +0x34, MipmapLevel +0x48 (left alone), GraphicFrame +0x4C,
//   ManagedTexture +0x50, BankFileIndex +0x58, LastUsedFrame +0x5C, TimeStamp +0x60 (left alone).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_VT_CMANAGEDTEXTUREOWNER
#define FABLE_RETAIL_CMANAGEDTEXTURE_LOCK
#define FABLE_RETAIL_CGRAPHICFRAME
#define FABLE_RETAIL_CGRAPHICFRAME_CTOR
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CENGINETEXTUREMORPH_CTORS
#define FABLE_RETAIL_CCOMPOSITESURFACECACHE_RELEASETEXTURE
#include "engine/CCompositeSurfaceCache.h"

CCompositeSurfaceCache::CCompositeSurfaceCache(CEngineSurfaceCompositionManager& owner)
    : Owner(&owner), CurrentMorph(0, 0), CachedMorph(0, 0), BankFileIndex(0), LastUsedFrame(0)
{
}
