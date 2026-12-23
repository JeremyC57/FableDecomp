// Leaf: ?CreateInternalPrimitive@CEnginePrimitiveManagerSpriteTrails@@UAEPAVCEngineInternalPrimitiveBase@@W4EEnginePrimitiveType@@@Z
// NF557 (2026-11-30, NF554-1 slot-named row): the manager onto engine/CEnginePrimitiveManagerSpriteTrails.h (declaration line 12, virtual, slot 1) with the PDB
//   parameter enum from engine/EEnginePrimitiveType.h; Ego_r.pdb / FableWin.pdb
//   ?CreateInternalPrimitive@CEnginePrimitiveManagerSpriteTrails@@UAEPAVCEngineInternalPrimitiveBase@@W4EEnginePrimitiveType@@@Z. Second check (NF542-2): Ego_r's
//   twin calls operator new then ??0CEngineInternalPrimitiveBase@@QAE@JK@Z at the same points. The primitive class keeps HEAD's row-local
//   model (unchanged). Was the row-local non-virtual ?CreateInternalPrimitive@CEnginePrimitiveManagerSpriteTrails@@QAEPAVCEngineInternalPrimitiveBase@@J@Z.
// CEnginePrimitiveManagerSpriteTrails::CreateInternalPrimitive(long type) -- only for type 0x14: allocate and construct a spritetrail primitive (0xb4 bytes: base type 0x14, flags 0x200000, the words at +0x68..+0x74 cleared); null when the allocation fails
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BCA8B0.
// Callees: operator new @ 0x00BFEA1A (non-throwing), CEngineInternalPrimitiveBase::CEngineInternalPrimitiveBase @ 0x00B8FF00 (0x14, 0x200000). Vtable 0x012A6A4C =
// CEngineInternalPrimitiveSpriteTrail (rtti-vtables.tsv). Shape: the type test `cmp [esp+4],0x14 ; je` precedes `push esi` (an early `xor eax,eax ; ret 4`); the zero register edi clears the words after the base constructor; `this` is unused.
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
class CMatrix3x4;
enum EEnginePrimitiveStatIndex;
template<class> class CIVCountedPointer;
namespace std { template<class, class, class, class> class map; template<class, class> struct pair; template<class> class allocator; template<class> struct less; }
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

    unsigned char _pad04[0x3c];                    // +0x04 .. +0x48
    CEngineInternalPrimitiveBase(long type, unsigned long flags);   // 0x00B8FF00
};

struct SZeroWords_68 {                           // 4 words cleared by its own inline constructor (after the vtable store)
    long m_0;
    long m_1;
    long m_2;
    long m_3;
    SZeroWords_68() : m_0(0), m_1(0), m_2(0), m_3(0) { }
};

class CEngineInternalPrimitiveSpriteTrail : public CEngineInternalPrimitiveBase { public:   // vtable 0x012A6A4C; 0xb4 bytes
    virtual ~CEngineInternalPrimitiveSpriteTrail();   // 0x00BCC340
    unsigned char _pad48[0x20];            // +0x48 .. +0x68 (not initialised here)
    SZeroWords_68 m_words68;               // +0x68 .. +0x78
    unsigned char _rest78[0x3c];           // +0x78 .. +0xb4 (not initialised here)
    virtual void Update(const CEnginePrimitive&, unsigned long);
    virtual bool GetWorldPosition(C3DVector&);

    CEngineInternalPrimitiveSpriteTrail() : CEngineInternalPrimitiveBase(0x14, 0x200000), m_words68() { }
};

#include "engine/EEnginePrimitiveType.h"
#include "engine/CEnginePrimitiveManagerSpriteTrails.h"

CEngineInternalPrimitiveBase* CEnginePrimitiveManagerSpriteTrails::CreateInternalPrimitive(EEnginePrimitiveType type)
{
    if (type != ENGINE_PRIMITIVE_SPRITE_TRAIL)
        return 0;
    return new CEngineInternalPrimitiveSpriteTrail;
}