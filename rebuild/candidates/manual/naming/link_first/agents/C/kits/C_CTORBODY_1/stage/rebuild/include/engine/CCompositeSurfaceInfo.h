#ifndef FABLE_ENGINE_CCOMPOSITESURFACEINFO_H
#define FABLE_ENGINE_CCOMPOSITESURFACEINFO_H
#ifdef FABLE_RETAIL_PASS22_STATIC_MESH_RENDER
// Both original PDB class/field/method records; native parent00BA1140 uses these original owners.
#include "engine/CBaseClass.h"
#include "engine/CCountedPointer.h"
#ifdef FABLE_RETAIL_CCOMPOSITESURFACEINFO_MORPH_PASS26
#include "engine/CCompositeSurfaceCache.h"
#include "fable_assert.h"
#endif
#ifdef FABLE_RETAIL_CCOMPOSITESURFACEINFO_SETCURRENTMORPH
// B3 opt-in (row 0x00BECBA0): needs FABLE_RETAIL_CCOMPOSITESURFACECACHE_SETCURRENTMORPH for the cache's member.
#include "engine/CCompositeSurfaceCache.h"
#include "fable_assert.h"
#endif
class CCompositeSurfaceCache;
class CCompositeSurfaceInfo:public CBaseClass {
public:
#ifdef FABLE_RETAIL_CCOMPOSITESURFACEINFO_INLINE_CTOR
 CCompositeSurfaceInfo() { }        // 0x00BED440; opt-in: both PDBs of the game flag it as written, not compiler-generated
#endif
#ifdef FABLE_RETAIL_CCOMPOSITESURFACEINFO_MORPH_PASS26
 CEngineTextureMorph& GetCurrentMorph()
 {
     FABLE_RETAIL_ASSERT(Cache.Get());
     return Cache->GetCurrentMorph();
 }
#endif
#ifdef FABLE_RETAIL_CCOMPOSITESURFACEINFO_SETCURRENTMORPH
 // B3 opt-in (row 0x00BECBA0 InitialiseCompositeSurfaces): FableWin.pdb ?SetCurrentMorph@CCompositeSurfaceInfo@@QAEXABVCEngineTextureMorph@@@Z
 // (0x02EE4460: the Cache assert, then Cache->SetCurrentMorph(morph); Ego_d.pdb lists it as a user member). FableWin's caller
 // 0x02EE4220 calls it; retail expands it (no assert in the release build).
 void SetCurrentMorph(const CEngineTextureMorph& morph)
 {
     FABLE_RETAIL_ASSERT(Cache.Get());
     Cache->SetCurrentMorph(morph);
 }
#endif
 CCountedPointer<CCompositeSurfaceCache> Cache;
};
FABLE_STATIC_ASSERT_AT(12, sizeof(CCompositeSurfaceInfo)==12);
#endif
#endif
