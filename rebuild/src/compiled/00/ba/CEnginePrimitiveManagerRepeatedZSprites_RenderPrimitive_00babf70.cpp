// CEnginePrimitiveManagerRepeatedZSprites::RenderPrimitive(CEngineInternalPrimitiveBase& primitive, EEngineRenderLayer layer, CEngineSubPrimitiveChain& chain) -- when enabled: take the camera distance; during an occlusion pass make sure the primitive has the pass's occlusion info and, unless it is too long occluded, queue an occlusion-test sub-primitive (result 1); otherwise store the sort depth and append the primitive to the batch list (result 2)
// Leaf: ?RenderPrimitive@CEnginePrimitiveManagerRepeatedZSprites@@UAE?AW4ERendered@@AAVCEngineInternalPrimitiveBase@@W4EEngineRenderLayer@@AAVCEngineSubPrimitiveChain@@@Z
// Name fix (PLAN3 S2_E2X, RTTI vtable slot + Ego_r.pdb / FableWin.pdb): the member is virtual in retail (its vftable slot, RTTI class CEnginePrimitiveManagerRepeatedZSprites);
//   the local model declares it public virtual, taking the PDB EEngineRenderLayer (MS forward enum) (the model already has its vptr, so nothing moves).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BABF70, length 384 bytes (with int3 padding; body 0x17d), `ret 0Ch` (virtual).
// Callees: operator new @ 0x00BFEA1A, CEnginePrimitiveOcclusionInfo ctor @ 0x00B2FA90, CEnginePrimitiveOcclusionManager::
//   GetOccludedFrames(CEnginePrimitiveOcclusionInfo*) @ 0x00B2FAC0 (global @ 0x01436E58, threshold at +0xc), the sub-primitive
//   pool operator new @ 0x00BEB540 (`__fastcall`, size 0x18) and the occlusion sub-primitive constructor @ 0x00B98B10
//   (manifest "CEngineSubPrimitive2DClockSprite" is propagated), CEngineSubPrimitiveRenderer::AddSubPrimitive(long list,
//   CEngineSubPrimitiveBase*, float, CEnginePrimitiveManager*) @ 0x00B84720 (global @ 0x01436E74), the batch vector's
//   _M_insert_overflow @ 0x00BAC720.
// Globals: camera @ 0x01436EA0 (world position +0x54), render settings @ 0x01436E78 (occlusion pass flag +0xbd, current
//   occlusion layer +0x78).
// Layout: manager Enable +0x08 (PDB), batch list (STLport vector of primitive pointers) +0x80; primitive as this chunk's
//   occlusion models (flags +0x0c, bit 1 of +0x34, occlusion info +0x48), world position +0x64, depth bias +0x70, sort
//   depth +0x8c. Modelled locally.
// Shape: the distance is the camera difference summed Z*Z + Y*Y + X*X on the x87 stack and kept in the dead `primitive`
//   argument slot; push_back is the inline STLport form whose value temporary reuses that slot.
// Naming (kit P2_NEI_1, 2026-12-18): 0x01436E74 binds ?GPSubPrimitiveRenderer@NEngineInternal@@3PAVCEngineSubPrimitiveRenderer@@A (was the descriptive g_pEngineSubPrimitiveRenderer) -- the Ego_d.pdb data symbol (one PDB name set, owner 2026-11-30), the spelling of the definer CEngine::Initialise 0x00B26360.
#include "fable_compiler.h"
#include <math.h>

#include "engine/C3DVector.h"

enum ESubPrimitiveType { };                       // the renderer's sort-list index (values unused here)
class CEnginePrimitiveOcclusionInfo {
public:
    virtual void v000();
    virtual void Destroy();                        // slot 1
    long RefCount;                                 // +0x04
    unsigned char _pad08[0x18];
    CEnginePrimitiveOcclusionInfo();               // 0x00B2FA90
    void Release() { if (--RefCount == 0) Destroy(); }
};
class CEnginePrimitiveOcclusionManager {
public:
    unsigned char _pad00[0xc];
    unsigned long MaxOccludedFrames;               // +0x0c
    long GetOccludedFrames(CEnginePrimitiveOcclusionInfo& info);   // 0x00B2FAC0
    FABLE_FORCEINLINE bool IsRecentlyVisible(CEnginePrimitiveOcclusionInfo* info) { return GetOccludedFrames(*info) <= MaxOccludedFrames; }
};
namespace NEngineInternal { extern CEnginePrimitiveOcclusionManager* GPPrimitiveOcclusionManager; }   // 0x01436E58 ?GPPrimitiveOcclusionManager@NEngineInternal@@3PAVCEnginePrimitiveOcclusionManager@@A (Ego_r.pdb + FableWin.pdb)

template <class T> class CIVCountedPointer {
public:
    T* Object;
    FABLE_FORCEINLINE void Assign(T* object)
    {
        if (Object) {
            Object->Release();
            Object = 0;
        }
        Object = object;
    }
};

class CEngineInternalPrimitiveBase {
public:
    void*                         _vptr;            // +0x00
    long                          RefCount;         // +0x04
    long                          Type;             // +0x08
    unsigned long                 EnginePrimitiveFlags;   // +0x0c
    unsigned char                 _pad10[0x24];
    unsigned char                 Flags;            // +0x34
    unsigned char                 _pad35[0x13];
    CIVCountedPointer<CEnginePrimitiveOcclusionInfo> OcclusionInfo[2];   // +0x48
    unsigned char                 _pad50[0x14];
    C3DVector                     WorldPosition;    // +0x64
    float                         DepthBias;        // +0x70
    unsigned char                 _pad74[0x18];
    float                         SortDepth;        // +0x8c
};

class CEnginePrimitiveManager;
class CEngineSubPrimitiveBase {
public:
    static void* __fastcall operator new(size_t size);   // 0x00BEB540 (sub-primitive pool)
};
class CEngineSubPrimitiveOcclusionTest : public CEngineSubPrimitiveBase {
public:
    unsigned char _body[0x18];
    CEngineSubPrimitiveOcclusionTest(CEngineInternalPrimitiveBase& parent);   // 0x00B98B10
};
class CEngineSubPrimitiveRenderer {
public:
    void AddSubPrimitive(ESubPrimitiveType type, CEngineSubPrimitiveBase* subPrimitive, float distance, CEnginePrimitiveManager* manager);   // 0x00B84720 (Ego_r/FableWin ?AddSubPrimitive@CEngineSubPrimitiveRenderer@@QAEXW4ESubPrimitiveType@@PAVCEngineSubPrimitiveBase@@MPAVCEnginePrimitiveManager@@@Z)
};
namespace NEngineInternal { extern CEngineSubPrimitiveRenderer* GPSubPrimitiveRenderer; }   // 0x01436E74

class CEngineCamera { public:
    unsigned char _pad00[0x54];
    C3DVector     WorldPosition;                    // +0x54
};
namespace NEngineInternal { extern CEngineCamera* GPCamera; }              // 0x01436EA0

// NF46 (round 7): the 0x01436E78 global is NEngineInternal::GPPrimitiveRendererSharedData (Ego_r.pdb / FableWin.pdb
// ?GPPrimitiveRendererSharedData@NEngineInternal@@3PAVCEnginePrimitiveRendererSharedData@@A); its fields are the Ego_r.pdb members of
// engine/CEnginePrimitiveRendererSharedData.h (CurrentOcclusionLayer +0x78, OcclusionEnable +0xBD); was a local CEngineRenderSettings / g_pEngineRenderSettings stand-in.
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERERSHAREDDATA_RENDERSETTINGS
#include "engine/CEnginePrimitiveRendererSharedData.h"
namespace NEngineInternal { extern CEnginePrimitiveRendererSharedData* GPPrimitiveRendererSharedData; }   // 0x01436E78

struct __true_type { __true_type() {} };
template <class T> struct CVector {                 // STLport vector<T>
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
    void _M_insert_overflow(T* pos, const T& x, const __true_type&, unsigned int n, bool atEnd);   // 0x00BAC720
    void push_back(const T& x)
    {
        if (_M_finish != _M_end_of_storage) {
            if (_M_finish)
                *_M_finish = x;
            ++_M_finish;
        }
        else
            _M_insert_overflow(_M_finish, x, __true_type(), 1, true);
    }
};

// Stand-in for the out-of-line STLport _M_insert_overflow @ 0x00BAC720, compiled above the graded function under
// auto_inline(off) so VC7.1 sees that the value is only read through its reference and the tag never touched (the
// GOTCHAS retry-10f rule): the push_back temporary then shares the dead `primitive` argument slot with the distance, as
// in retail. Only RenderPrimitive is graded.
void GrowPrimitiveList(CEngineInternalPrimitiveBase** pos, CEngineInternalPrimitiveBase* value);
#pragma auto_inline(off)
template <> void CVector<CEngineInternalPrimitiveBase*>::_M_insert_overflow(CEngineInternalPrimitiveBase** pos,
    CEngineInternalPrimitiveBase* const& x, const __true_type&, unsigned int n, bool atEnd)
{
    GrowPrimitiveList(pos, x);
}
#pragma auto_inline(on)

class CEngineSubPrimitiveChain;
enum ERendered { RENDERED_NOTHING = 0, RENDERED_OCCLUSION = 1, RENDERED_SUB_PRIMITIVES = 2 };

enum EEngineRenderLayer;                           // MS forward enum (int-sized), the PDB layer type
class CEnginePrimitiveManagerRepeatedZSprites {
public:
    virtual ERendered RenderPrimitive(CEngineInternalPrimitiveBase& primitive, EEngineRenderLayer layer, CEngineSubPrimitiveChain& chain);
    void*         SceneList;                        // +0x04
    bool          Enable;                           // +0x08
    unsigned char _pad09[0x80 - 0x09];
    CVector<CEngineInternalPrimitiveBase*> Primitives;   // +0x80
};

ERendered CEnginePrimitiveManagerRepeatedZSprites::RenderPrimitive(CEngineInternalPrimitiveBase& primitive, EEngineRenderLayer layer,
                                                                  CEngineSubPrimitiveChain& chain)
{
    if (!Enable)
        return RENDERED_NOTHING;
    float dx = primitive.WorldPosition.X - NEngineInternal::GPCamera->WorldPosition.X;
    float dy = primitive.WorldPosition.Y - NEngineInternal::GPCamera->WorldPosition.Y;
    float dz = primitive.WorldPosition.Z - NEngineInternal::GPCamera->WorldPosition.Z;
    float distance = (float)sqrt(dx * dx + dy * dy + dz * dz);
    if (NEngineInternal::GPPrimitiveRendererSharedData->OcclusionEnable) {
        long occlusion = NEngineInternal::GPPrimitiveRendererSharedData->CurrentOcclusionLayer;
        if (!(primitive.Flags & 2) && occlusion != -1) {
            if (primitive.EnginePrimitiveFlags & 0x4000)
                goto queue;
            if (!primitive.OcclusionInfo[occlusion].Object)
                primitive.OcclusionInfo[occlusion].Assign(new CEnginePrimitiveOcclusionInfo);
        }
        if (!(primitive.EnginePrimitiveFlags & 0x4000)) {
            if (occlusion != -1) {
                CEnginePrimitiveOcclusionInfo* info = primitive.OcclusionInfo[occlusion].Object;
                if (info) {
                    if (NEngineInternal::GPPrimitiveOcclusionManager->IsRecentlyVisible(info))
                        goto queue;
                }
            }
            NEngineInternal::GPSubPrimitiveRenderer->AddSubPrimitive((ESubPrimitiveType)7, new CEngineSubPrimitiveOcclusionTest(primitive), distance,
                                                           (CEnginePrimitiveManager*)this);
            return RENDERED_OCCLUSION;
        }
    }
queue:
    primitive.SortDepth = distance - primitive.DepthBias;
    Primitives.push_back(&primitive);
    return RENDERED_SUB_PRIMITIVES;
}