// CEnginePrimitiveManagerText::CreateInternalPrimitive(long type) -- type 5: allocate a 3D text primitive (0x68 bytes, flags 0x2000000); type 0x27: a 2D text primitive (0x6c bytes, flags 0x80000000); null for any other type or a failed allocation
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BC68B0, length 125 bytes (+ int3 padding).
// Callees: operator new @ 0x00BFEA1A (non-throwing), CEngineInternalPrimitiveBase::CEngineInternalPrimitiveBase @
// 0x00B8FF00 (type, flags), CWideString::CWideString() @ 0x0099AED0 (the Text member at +0x60). Vtables 0x012A676C =
// CEngineInternalPrimitiveText, 0x012A67E4 = CEngineInternalPrimitive2DText (rtti-vtables.tsv).
// Layout: PDB CEngineInternalPrimitiveText (0x68): base (0x48), Pos +0x48, Scale +0x54, Colour +0x58, ScaleIn3D +0x5c,
// Text +0x60, Font +0x64; CEngineInternalPrimitive2DText (0x6c) derives from it and adds Layer at +0x68.
// Shape: a two-case `switch` on the type (compare 5 first, its block placed after the 0x27 block); each case is the
// inlined constructor chain: base call, the text class's vtable, the CWideString member constructor, and for the
// 2D class its own vtable last; `this` is unused.
// Leaf: ?CreateInternalPrimitive@CEnginePrimitiveManagerText@@UAEPAVCEngineInternalPrimitiveBase@@W4EEnginePrimitiveType@@@Z
// Name fix (PLAN3 S2_E2U, RTTI vtable slot + Ego_r.pdb): the member is virtual in retail (its vftable slot, RTTI class CEnginePrimitiveManagerText); the local model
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

class CWideString {
public:
    void* m_pStringData;
    CWideString();                                 // 0x0099AED0
    ~CWideString();                                // 0x0099B510
};

class CEngineInternalPrimitiveText : public CEngineInternalPrimitiveBase { public:   // vtable 0x012A676C; 0x68 bytes
    float         Pos[3];                          // +0x48 C3DVector
    float         Scale;                           // +0x54
    unsigned long Colour;                          // +0x58 CRGBColour
    bool          ScaleIn3D;                       // +0x5c
    CWideString   Text;                            // +0x60
    void*         Font;                            // +0x64 CFontBank*
    virtual void Update(const CEnginePrimitive&, unsigned long);

    CEngineInternalPrimitiveText(long type, unsigned long flags) : CEngineInternalPrimitiveBase(type, flags) { }
};

struct CEngineInternalPrimitive2DText : CEngineInternalPrimitiveText {   // vtable 0x012A67E4; 0x6c bytes
    long Layer;                                    // +0x68 EEngine2DLayer
    virtual void Update(const CEnginePrimitive&, unsigned long);

    CEngineInternalPrimitive2DText() : CEngineInternalPrimitiveText(0x27, 0x80000000) { }
};

enum EEnginePrimitiveType;                         // MS forward enum (int-sized)
class CEnginePrimitiveManagerText { public:
    virtual CEngineInternalPrimitiveBase* CreateInternalPrimitive(EEnginePrimitiveType type);
};

CEngineInternalPrimitiveBase* CEnginePrimitiveManagerText::CreateInternalPrimitive(EEnginePrimitiveType type)
{
    switch (type) {
    case 5:
        return new CEngineInternalPrimitiveText(5, 0x2000000);
    case 0x27:
        return new CEngineInternalPrimitive2DText;
    }
    return 0;
}