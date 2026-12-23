// CEngineInternalPrimitive2DViewport::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated destructor (Primitives destroyed, then the inline CIVCountedPointeeBase destructor's vtable store) and the flag-tested operator delete
// Leaf: ??_GCEngineInternalPrimitive2DViewport@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BE25F0, 42 bytes (+ int3 padding), thiscall `ret 4`, returns this.
// Identity (proven): CEngineInternalPrimitive2DViewport::`scalar deleting destructor'; evidence: it is slot 0 of vtable 0x012A7F14 (RTTI .?AVCEngineInternalPrimitive2DViewport@@,
//   bases .?AVCEngineInternalPrimitiveBase@@(+0) .?AVCEnginePersistentPrimitiveBase@@(+0) .?AVCIVCountedPointeeBase@@(+0)), it destroys Primitives at +0x94 (Ego_r.pdb CArray<CEnginePrimitiveHandle> Primitives +0x94) and stores the
//   CIVCountedPointeeBase vtable 0x012354D0 (RTTI .?AVCIVCountedPointeeBase@@).
// Label: the manifest's "`scalar_deleting_destructor'" is propagated (family H085: six deleting destructors of classes whose only non-trivial
//   member is one object at +8 / +0x94; retail has no identical-code folding, so each address is its own class's ??_G).
// Callees: CArray<CEnginePrimitiveHandle>::~CArray 0x00AF7210 on Primitives (each handle's virtual destructor, then the block), operator delete 0x00BFE9BC.
// Shape: CEngineInternalPrimitive2DViewport has no user-declared destructor (no own vtable store); CIVCountedPointeeBase's `virtual ~CIVCountedPointeeBase() { }` is inline
//   and stores its vtable; the vtable (and so this ??_G) is emitted by the construction helper below. Local classes, Review at landing.
void __cdecl operator delete(void* block);         // 0x00BFE9BC
namespace std {
template <class _Tp> class allocator { };
template <class _Tp, class _Alloc = allocator<_Tp> > class vector {   // retail: 12 bytes
public:
    _Tp* _M_start;
    _Tp* _M_finish;
    _Tp* _M_end_of_storage;
    vector();
    ~vector();
};
}
// 0x00AF7210 is the engine library's CArray<CEnginePrimitiveHandle> destructor (Ego_r.pdb: the engine members are
//   CArray<CEnginePrimitiveHandle>, and ??1?$CArray@VCEnginePrimitiveHandle@@@@QAE@XZ is a PDB symbol); the game's
//   byte-identical std::vector<CEnginePrimitiveHandle>::~vector is 0x00440C40 (CTCInventoryExperience members).
//   Two retail addresses cannot share one COMDAT name, so the engine copy is the CArray destructor.
template <class T> class CArray : public std::vector<T> {        // retail CArray: an STLport vector (12 bytes)
public:
    ~CArray();                                              // 0x00AF7210
};
class CEnginePrimitiveHandle;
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
namespace std { template<class,class,class,class> class map; }
namespace std { template<class,class> struct pair; }
namespace std { template<class> struct less; }
template<class> class CIVCountedPointer;
class CIVCountedPointeeBase {                               // vtable 0x012354D0
public:
    virtual ~CIVCountedPointeeBase() { }
    virtual void Delete() const;                                                               // slot 1  0x0042D930
public:
    
    long RefCount;                                          // +0x04
};
class CEnginePersistentPrimitiveBase : public CIVCountedPointeeBase {
public:
    // slot 0: the implicit destructor, 0x00B8FFE0
    virtual void CollectStats(std::map<unsigned long,unsigned long,std::less<unsigned long>,std::allocator<std::pair<unsigned long const ,unsigned long> > > &, EEnginePrimitiveStatIndex, unsigned long) const = 0; // slot 2
protected:
    virtual void NotifyReleased(const CEnginePrimitiveHandle &);                               // slot 3  0x00B8FFC0
    virtual bool WasRendered() const;                                                          // slot 4  0x00B8FFD0
public:
    unsigned char PersistentData[0x40];                     // +0x08 .. +0x47 (trivially destructible)
};
class CEngineInternalPrimitiveBase : public CEnginePersistentPrimitiveBase {
public:
    // slot 0: the implicit destructor, 0x00B90000
    virtual void CollectStats(std::map<unsigned long,unsigned long,std::less<unsigned long>,std::allocator<std::pair<unsigned long const ,unsigned long> > > &, EEnginePrimitiveStatIndex, unsigned long) const; // slot 2  0x00B3AA90
protected:
    virtual void NotifyReleased(const CEnginePrimitiveHandle &);                               // slot 3  0x00B8FF70
    virtual bool WasRendered() const;                                                          // slot 4  0x00B3AAA0
public:
    virtual void Update(const CEnginePrimitive &, unsigned long);                              // slot 5  0x00B8FD80
    virtual unsigned long AddChildPrimitive(const CEnginePrimitive &, unsigned long);          // slot 6  0x00B8FD90
    virtual void SetChildPrimitive(unsigned long, const CEnginePrimitive &, unsigned long);    // slot 8  0x00B8FDA0
    virtual void SetChildPrimitive(unsigned long, CEnginePrimitiveHandle &, const CEnginePrimitive &, unsigned long); // slot 7  0x00B8FDB0
    virtual void GetChildPrimitiveHandle(unsigned long, CEnginePrimitiveHandle &);             // slot 9  0x00B8FDC0
    virtual void ClearChildPrimitive(unsigned long);                                           // slot 10  0x00B8FDD0
    virtual void ClearAllChildPrimitives();                                                    // slot 11  0x00B8FDE0
    virtual CEnginePersistentPrimitiveBase *GetChildPrimitive(unsigned long);                  // slot 12  0x00B3A980
    virtual CEngineFadeDistance GetFadeDistance() const;                                       // slot 13  0x00B3A990
    virtual void PostRender();                                                                 // slot 14  0x00B3A9B0
    virtual bool GetWorldPosition(C3DVector &);                                                // slot 15  0x00B3A9C0
    virtual bool GetBoundingBoxTransform(CMatrix3x4 &);                                        // slot 16  0x00B3A9D0
    virtual bool GetBoundingBoxWorldSpace(C3DBoundingBox &);                                   // slot 17  0x00B3A9E0
    virtual bool GetBoundingSphereWorldSpace(C3DBoundingSphere &);                             // slot 18  0x00B3A9F0
    virtual bool GetBoundingSphereRadiusWorldSpace(float &);                                   // slot 19  0x00B3AA00
    virtual bool IsInsideFrustum(const CEngineCamera &, bool);                                 // slot 20  0x00B3AA10
    virtual bool GetObjectTransform(CMatrix3x4 &) const;                                       // slot 21  0x00B3AA20
    virtual bool SetObjectTransform(const CMatrix3x4 &);                                       // slot 22  0x00B3AA30
    virtual void SetAnimation(const CEnginePrimitiveAnimation &);                              // slot 23  0x00B3AA40
    virtual void SetPosition(const CEnginePrimitivePosition &);                                // slot 24  0x00B3AA50
    virtual void SetMeshEffect(const CIVCountedPointer<CEngineMeshEffect> &);                  // slot 25  0x00B3AA60
    virtual bool GetMeshEffect(CIVCountedPointer<CEngineMeshEffect> &) const;                  // slot 26  0x00B3AA70
    virtual CEngineInternalPrimitiveOcclusionBase *GetAsOcclusionPrimitive();                  // slot 27  0x00B3AA80
};
class CEngineInternalPrimitive2DViewport : public CEngineInternalPrimitiveBase {
public:
    // slot 0: the implicit destructor, 0x00BE25F0
    virtual void Update(const CEnginePrimitive &, unsigned long);                              // slot 5  0x00BE1C10
    virtual unsigned long AddChildPrimitive(const CEnginePrimitive &, unsigned long);          // slot 6  0x00BE2310
    virtual void SetChildPrimitive(unsigned long, const CEnginePrimitive &, unsigned long);    // slot 8  0x00BE23F0
    virtual void ClearChildPrimitive(unsigned long);                                           // slot 10  0x00BE2120
    virtual void ClearAllChildPrimitives();                                                    // slot 11  0x00BE22C0
    virtual CEnginePersistentPrimitiveBase *GetChildPrimitive(unsigned long);                  // slot 12  0x00BE1DF0
    virtual void PostRender();                                                                 // slot 14  0x00BE1DB0
    virtual unsigned long GetRenderLayerMask() const;                                          // slot 28  0x00BE1B80
public:
    unsigned char ViewportData[0x94 - 0x48];                // +0x48 Viewport .. +0x90 Layer (trivially destructible)
    CArray<CEnginePrimitiveHandle> Primitives;              // +0x94
};

// VC7.1 emits a class's vtable (and the deleting destructor it references) in every translation
// unit that constructs the object; this helper is that construction, nothing more.
void* MakeOne_00be25f0()
{
    return new CEngineInternalPrimitive2DViewport;
}