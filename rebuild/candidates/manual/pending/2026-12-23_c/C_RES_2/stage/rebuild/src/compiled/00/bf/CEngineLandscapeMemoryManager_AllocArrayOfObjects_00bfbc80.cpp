// CEngineLandscapeMemoryManager::AllocArrayOfObjects(long count, void* owner) -- [T = CLocalDetailPrimitiveMeshZSpriteBatch::CObject] allocate a count-element array of z-sprite batch objects from the landscape virtual memory (refusing a byte size outside 0..0x7fffffff) and default-construct every element
// Leaf: ??$AllocArrayOfObjects@VCObject@CLocalDetailPrimitiveMeshZSpriteBatch@@@CEngineLandscapeMemoryManager@@QAEPAVCObject@CLocalDetailPrimitiveMeshZSpriteBatch@@JPAVCMovableResource@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BFBC80, length 145 bytes (+ int3 padding), `ret 8`; called out of line by the landed
// CLocalDetailPrimitiveMeshZSpriteBatch::Load 0x00BFB210 (which models it as this member template).
// Callees: __allmul @ 0x00BFEB50 (the 64-bit `count * 0x4c` size check), CEngineLandscapeMemoryManager::AllocVirtual(long, void*)
// @ 0x00BD9AF0, CBaseClass::CBaseClass @ 0x0099A2D0 (the primitive handle's base; manifest "CBase").
// Layout: Ego_r.pdb CLocalDetailPrimitiveMeshZSpriteBatch::CObject (0x4c): Matrix +0, Scale +0x30, BoundingSphere +0x34 (C3DVector
// Centre + Radius, zeroed by its inline constructor), PrimitiveHandle +0x44 (CEnginePrimitiveHandle: vtable 0x0122F598 + handle).
// Shape: the inline IsValidPosition test (`p >= 0 && p <= 0x7fffffff` on the __int64 product), the allocation result homed in
// the dead `count` argument slot, then a placement-new loop (`new (p) T` keeps its null test) counting down in ebp with the
// element pointer advanced by 0x4c; members are built in declaration order (bounding-sphere zeroes, handle base call, vtable, handle 0).
#define FABLE_RETAIL_LOCAL_DETAIL_RENDER_PASS29
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CLOCALDETAILPRIMITIVEMESHZSPRITEBATCH_COBJECT_DTOR_DECL
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER_ALLOCARRAYOFOBJECTS
#include "engine/CLocalDetailPrimitiveMeshZSpriteBatch.h"
#include "engine/CEngineLandscapeMemoryManager.h"

template CLocalDetailPrimitiveMeshZSpriteBatch::CObject*
CEngineLandscapeMemoryManager::AllocArrayOfObjects<CLocalDetailPrimitiveMeshZSpriteBatch::CObject>(long count, CMovableResource* parent);
