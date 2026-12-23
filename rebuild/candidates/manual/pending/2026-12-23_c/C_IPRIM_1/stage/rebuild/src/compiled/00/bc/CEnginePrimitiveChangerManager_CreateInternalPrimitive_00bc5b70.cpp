// CEnginePrimitiveChangerManager::CreateInternalPrimitive(long) -- allocate and construct a changer primitive (0x64 bytes: base type 2, flags 0, the empty handle vector, no current child, post-render enabled); null when the allocation fails
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BC5B70, length 80 bytes.
// Callees: operator new @ 0x00BFEA1A (non-throwing: `cmp esi,edi ; je` on the zero register), CEngineInternalPrimitiveBase::CEngineInternalPrimitiveBase @ 0x00B8FF00
// (type 2, flags 0). Vtable 0x012A662C = CEngineInternalPrimitiveChanger (rtti-vtables.tsv). Shape: the inlined changer constructor stores the vtable, zeroes the
// handle vector (+0x48..+0x54) and the flags (+0x60) from edi, ORs bit 3 into the byte at +0x34 (`mov al ; or al,8 ; mov`), and stores -1 into the current index
// (+0x58) last; the argument is unused.
// Leaf: ?CreateInternalPrimitive@CEnginePrimitiveChangerManager@@UAEPAVCEngineInternalPrimitiveBase@@W4EEnginePrimitiveType@@@Z
// Name fix (PLAN3 S2_E2U, RTTI vtable slot + Ego_r.pdb): the member is virtual in retail (its vftable slot, RTTI class CEnginePrimitiveChangerManager); the local model
//   declares it public virtual, taking EEnginePrimitiveType (MS forward enum, as engine/CEnginePrimitive.h); the model has no data members, so nothing moves.
void* __cdecl operator new(unsigned int size);     // 0x00BFEA1A

#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_PARTICLE_GROUP_DESTRUCTOR_PASS29
#include "engine/CEnginePersistentPrimitiveBase.h"
// Types that the virtual functions below name (declarations only)
class C3DBoundingBox;
class C3DBoundingSphere;
class C3DVector;
class CEngineCamera;
class CEngineFadeDistance;
class CEngineInternalPrimitiveOcclusionBase;
class CEngineMeshEffect;
class CEnginePersistentPrimitiveBase;
class CEnginePrimitive;
class CEnginePrimitiveAnimation;
class CEnginePrimitiveHandle;
class CEnginePrimitivePosition;
class CEnginePrimitiveTypeList;
class CEngineSubPrimitiveBase;
class CEngineSubPrimitiveChain;
class CMatrix3x4;
enum EEnginePrimitiveStatIndex;
enum EEnginePrimitiveType;
enum EEngineRenderLayer;
enum ERenderPassType;
enum ERendered;
enum ESubPrimitiveType;
template<class> class CIVCountedPointer;
namespace std { template<class, class, class, class> class map; template<class, class> struct pair; template<class> class allocator; template<class> struct less; }
namespace NEngineShadowRenderer { class CShadowSceneContext; }
class CEngineInternalPrimitiveBase : public CEnginePersistentPrimitiveBase { public:              // engine/CEngineInternalPrimitiveBase.h (PDB, 0x48 bytes): the base constructor takes (type, flags)
    virtual ~CEngineInternalPrimitiveBase() { }
    virtual void CollectStats(std::map<unsigned long,unsigned long,std::less<unsigned long>,std::allocator<std::pair<unsigned long const ,unsigned long> > >&, EEnginePrimitiveStatIndex, unsigned long) const;
protected:
    virtual void NotifyReleased(const CEnginePrimitiveHandle&);
    virtual bool WasRendered() const;
public:
    virtual void Update(const CEnginePrimitive&, unsigned long);
    virtual unsigned long AddChildPrimitive(const CEnginePrimitive&, unsigned long);
    virtual void SetChildPrimitive(unsigned long, const CEnginePrimitive&, unsigned long);
    virtual void SetChildPrimitive(unsigned long, CEnginePrimitiveHandle&, const CEnginePrimitive&, unsigned long);
    virtual void GetChildPrimitiveHandle(unsigned long, CEnginePrimitiveHandle&);
    virtual void ClearChildPrimitive(unsigned long);
    virtual void ClearAllChildPrimitives();
    virtual CEnginePersistentPrimitiveBase* GetChildPrimitive(unsigned long);
    virtual CEngineFadeDistance GetFadeDistance() const;
    virtual void PostRender();
    virtual bool GetWorldPosition(C3DVector&);
    virtual bool GetBoundingBoxTransform(CMatrix3x4&);
    virtual bool GetBoundingBoxWorldSpace(C3DBoundingBox&);
    virtual bool GetBoundingSphereWorldSpace(C3DBoundingSphere&);
    virtual bool GetBoundingSphereRadiusWorldSpace(float&);
    virtual bool IsInsideFrustum(const CEngineCamera&, bool);
    virtual bool GetObjectTransform(CMatrix3x4&) const;
    virtual bool SetObjectTransform(const CMatrix3x4&);
    virtual void SetAnimation(const CEnginePrimitiveAnimation&);
    virtual void SetPosition(const CEnginePrimitivePosition&);
    virtual void SetMeshEffect(const CIVCountedPointer<CEngineMeshEffect>&);
    virtual bool GetMeshEffect(CIVCountedPointer<CEngineMeshEffect>&) const;
    virtual CEngineInternalPrimitiveOcclusionBase* GetAsOcclusionPrimitive();

    unsigned char _pad04[0x28];                    // +0x04 .. +0x34
    unsigned char PostRenderEnable;                // +0x34 bitfield group: bit 3 = post-render enabled
    unsigned char _pad35[0x13];                    // +0x35 .. +0x48
    CEngineInternalPrimitiveBase(long type, unsigned long flags);   // 0x00B8FF00
};

class CEnginePrimitiveHandle { public: long m_id; CEngineInternalPrimitiveBase* m_pPrimitive; };

struct CRetailHandleVector {                       // VC6 Dinkumware vector<CEnginePrimitiveHandle> plus a fourth word the changer clears with it
    CEnginePrimitiveHandle* m_pFirst;
    CEnginePrimitiveHandle* m_pLast;
    CEnginePrimitiveHandle* m_pEnd;
    long                    m_reserved;
    CRetailHandleVector() : m_pFirst(0), m_pLast(0), m_pEnd(0), m_reserved(0) { }
};

struct CEngineInternalPrimitiveChanger : CEngineInternalPrimitiveBase {   // vtable 0x012A662C; 0x64 bytes
    virtual ~CEngineInternalPrimitiveChanger();    // 0x00BC5F50
    CRetailHandleVector Primitives;                // +0x48 .. +0x58 (four words)
    long                m_currentIndex;            // +0x58 (-1 = none)
    long                _pad5c;                    // +0x5c (not initialised)
    unsigned long       m_flags;                   // +0x60
    virtual void Update(const CEnginePrimitive&, unsigned long);
    virtual void SetChildPrimitive(unsigned long, const CEnginePrimitive&, unsigned long);
    virtual void ClearChildPrimitive(unsigned long);
    virtual void ClearAllChildPrimitives();
    virtual CEnginePersistentPrimitiveBase* GetChildPrimitive(unsigned long);
    virtual void PostRender();
    virtual bool GetWorldPosition(C3DVector&);
    virtual bool GetBoundingBoxTransform(CMatrix3x4&);
    virtual bool GetBoundingBoxWorldSpace(C3DBoundingBox&);
    virtual bool GetBoundingSphereWorldSpace(C3DBoundingSphere&);
    virtual bool GetBoundingSphereRadiusWorldSpace(float&);
    virtual bool IsInsideFrustum(const CEngineCamera&, bool);
    virtual void SetAnimation(const CEnginePrimitiveAnimation&);
    virtual void SetPosition(const CEnginePrimitivePosition&);
    virtual CEngineInternalPrimitiveOcclusionBase* GetAsOcclusionPrimitive();

    CEngineInternalPrimitiveChanger()
        : CEngineInternalPrimitiveBase(2, 0), Primitives(), m_flags(0)
    {
        PostRenderEnable |= 8;
        m_currentIndex = -1;
    }
};

enum EEnginePrimitiveType;                         // MS forward enum (int-sized)
#define FABLE_RETAIL_PASS22_RENDERUTIL_COMPLETE_ORIGINAL_DECLARATION
#include "engine/CEnginePrimitiveManager.h"
class CEnginePrimitiveChangerManager : public CEnginePrimitiveManager { public:
    virtual CEngineInternalPrimitiveBase* CreateInternalPrimitive(EEnginePrimitiveType type);
    virtual void GetSupportedTypes(CEnginePrimitiveTypeList&) const;
    virtual ERendered RenderPrimitive(CEngineInternalPrimitiveBase&, EEngineRenderLayer, CEngineSubPrimitiveChain&);
    virtual ERendered RenderPrimitiveToShadowBuffer(CEngineInternalPrimitiveBase&);
    virtual bool PreloadPrimitive(CEngineInternalPrimitiveBase&, const C3DVector&, unsigned long);

};

CEngineInternalPrimitiveBase* CEnginePrimitiveChangerManager::CreateInternalPrimitive(EEnginePrimitiveType type)
{
    return new CEngineInternalPrimitiveChanger;
}