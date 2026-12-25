// CLocalDetailPrimitiveMeshZSpriteBatch::CLocalDetailPrimitiveMeshZSpriteBatch(const CLocalDetailObjectCollectionType* type, CLocalDetailCacheMap* map) -- the local-detail primitive base, this class's vtable, an empty z-sprite primitive handle, then the object and z-sprite arrays and the mesh-handle flag cleared
// Leaf: ??0CLocalDetailPrimitiveMeshZSpriteBatch@@QAE@PBVCLocalDetailObjectCollectionType@@PAVCLocalDetailCacheMap@@@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BFAC70, 78 bytes, thiscall, `ret 8`, returns this.
// Identity (proven): stores vtable 0x012A82D8 (RTTI .?AVCLocalDetailPrimitiveMeshZSpriteBatch@@, slot 0 = ??_G 0x00BFBD80);
//   Ego_r.pdb ??0CLocalDetailPrimitiveMeshZSpriteBatch@@QAE@PBVCLocalDetailObjectCollectionType@@PAVCLocalDetailCacheMap@@@Z
//   (the only constructor in the PDB name set; same argument list as the landed sibling ctors 0x00BDFB50 / 0x00BFAA80).
// Callees: CBaseClass::CBaseClass 0x0099A2D0 (the ZSpriteHandle's base); vtable 0x0122F598 CEnginePrimitiveHandle.
// Layout (Ego_r.pdb, 0x50): CLocalDetailPrimitiveBase 0x38, Objects +0x38, ZSpriteEntries +0x3C, ObjectCount +0x40,
//   HasMeshPrimitiveHandles +0x44, ZSpriteHandle CEnginePrimitiveHandle +0x48.
// Shape: the landed 0x00BFAA80 model; ObjectCount is left uninitialised (retail never stores +0x40).
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_LOCAL_DETAIL_RENDER_PASS29
#define FABLE_RETAIL_CLOCALDETAILPRIMITIVEBASE_TABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CLOCALDETAILPRIMITIVEMESHZSPRITEBATCH_LOAD
#define FABLE_RETAIL_CLOCALDETAILPRIMITIVEMESHZSPRITEBATCH_ONPOSTRELOCATION
#define FABLE_RETAIL_CLOCALDETAILPRIMITIVEMESHZSPRITEBATCH_TABLE
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER
#include "engine/CLocalDetailPrimitiveMeshZSpriteBatch.h"
#include "engine/CEngineLandscapeRenderer.h"

class CEngineLandscapeMemoryManager {
public:
    void FreeVirtual(void* block);                       // 0x00BD9B90
};
inline void __fastcall CLocalDetailPrimitiveMeshZSpriteBatch::operator delete(void* block, CMovableResource* owner) { NEngineInternal::GPLandscapeRenderer->MemoryManager->FreeVirtual(block); }

CLocalDetailPrimitiveMeshZSpriteBatch::CLocalDetailPrimitiveMeshZSpriteBatch(const CLocalDetailObjectCollectionType* type, CLocalDetailCacheMap* map)
    : CLocalDetailPrimitiveBase(type, map)
{
    Objects = 0;
    ZSpriteEntries = 0;
    HasMeshPrimitiveHandles = false;
}
