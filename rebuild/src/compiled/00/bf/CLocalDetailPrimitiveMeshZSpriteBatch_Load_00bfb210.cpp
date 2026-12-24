// CLocalDetailPrimitiveMeshZSpriteBatch::Load(CDataInputStream& stream) -- read the bounding box and sphere, the object count, allocate the 0x4c-byte objects from the landscape memory manager and read each one's matrix, scale and 16-byte block, then allocate and bulk-read the 16-byte z-sprite entries; false when either allocation fails
// Leaf: ?Load@CLocalDetailPrimitiveMeshZSpriteBatch@@UAE_NAAVCDataInputStream@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BFB210, length 896 bytes (+ int3 padding), `ret 4` (primitive vtable slot 8,
//   the catalog's "vfunc_8"; CObjectTypeCollection::Load 0x00BDE680 calls slot 8 as Load(stream)).
// Callees: CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0, CEngineLandscapeMemoryManager::
//   AllocArrayOfObjects<CObject>(count, owner) 0x00BFBC80 (out of line), CEngineLandscapeMemoryManager::AllocVirtual
//   0x00BD9AF0 (inside the inlined AllocArray<CObjectEntry>), __allmul 0x00BFEB50 (the 64-bit size check).
//   The manager is [[0x01436EA8]+0x6b0].
// Layout (PDB): BoundingBox +0x08 (0x18), BoundingSphere +0x20 (0x10), Objects +0x38, ZSpriteEntries +0x3c, ObjectCount +0x40;
//   CObject is 0x4c bytes (CMatrix3x4 +0, a float +0x30, a 16-byte block +0x34).
// Shape: the inline Read of the landed CDataInputStream::ReadCompressed 0x00995FB0 (size <= 0 guard, `size <= remaining`);
//   the count comes from an inline ReadLong() (its fast path keeps the value in eax), the inlined AllocArray tests the
//   64-bit size as `if (valid) return Alloc(...); return 0;` (valid path falls through); the manager is read once into a
//   named local used by both allocations; the scale goes through a local homed in the dead
//   stream-argument slot.
#define FABLE_RETAIL_LOCAL_DETAIL_RENDER_PASS29
#define FABLE_RETAIL_CLOCALDETAILPRIMITIVEMESHZSPRITEBATCH_LOAD
#define FABLE_RETAIL_CLOCALDETAILPRIMITIVEMESHZSPRITEBATCH_COBJECT_DTOR_DECL
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER_ALLOCARRAYOFOBJECTS
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER
#include "engine/CLocalDetailPrimitiveMeshZSpriteBatch.h"
#include "engine/CEngineLandscapeMemoryManager.h"
#include "engine/CEngineLandscapeRenderer.h"
#include "engine/CDataInputStream.h"

bool CLocalDetailPrimitiveMeshZSpriteBatch::Load(CDataInputStream& stream)
{
    stream.Read(&BoundingBox, sizeof(BoundingBox));
    stream.Read(&BoundingSphere, sizeof(BoundingSphere));
    ObjectCount = stream.ReadSLONG();
    CEngineLandscapeMemoryManager* manager = NEngineInternal::GPLandscapeRenderer->MemoryManager;
    Objects = manager->AllocArrayOfObjects<CObject>(ObjectCount, this);
    if (Objects == 0)
        return false;
    for (long i = 0; i < ObjectCount; ++i) {
        stream.Read(&Objects[i].Matrix, sizeof(Objects[i].Matrix));
        Objects[i].Scale = stream.ReadFloat();
        stream.Read(&Objects[i].BoundingSphere, sizeof(Objects[i].BoundingSphere));
    }
    ZSpriteEntries = manager->AllocArrayOfObjects<NEnginePrimitiveManagerRepeatedZSprites::CObjectEntry>(ObjectCount, this);
    if (ZSpriteEntries == 0)
        return false;
    stream.Read(ZSpriteEntries, ObjectCount * sizeof(NEnginePrimitiveManagerRepeatedZSprites::CObjectEntry));
    return true;
}

// The instance for CObject is its own row, 0x00BFBC80, and retail calls it out of line. It is only declared here, so that this object
// does not write out CObject's constructor and the primitive handle's destructor a second time. It stands behind the function because VC7.1 stops with an internal
// error on it when it stands before.
extern template CLocalDetailPrimitiveMeshZSpriteBatch::CObject*
CEngineLandscapeMemoryManager::AllocArrayOfObjects<CLocalDetailPrimitiveMeshZSpriteBatch::CObject>(long count, CMovableResource* parent);   // 0x00BFBC80
