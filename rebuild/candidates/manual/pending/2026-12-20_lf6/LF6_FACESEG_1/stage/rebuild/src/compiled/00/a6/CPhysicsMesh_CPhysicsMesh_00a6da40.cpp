// CPhysicsMesh::CPhysicsMesh(const C3DMeshFile& file, CMovableResourceMemoryPool* pool) -- build a physics mesh from a mesh file: empty helper/dummy maps, face/point/navigation arrays and containment maps, cleared bounding sphere and segment tree, one reference; then read the mesh, helper and containment data and derive the navigation, bounding, segmentation and centre-of-gravity information
// Leaf: ??0CPhysicsMesh@@QAE@ABVC3DMeshFile@@PAVCMovableResourceMemoryPool@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A6DA40, 255 bytes, `ret 8`. PDB: ??0CPhysicsMesh@@QAE@ABVC3DMeshFile@@PAVCMovableResourceMemoryPool@@@Z.
//   Called from 0x00A25D90. Vtable 0x0129DC68 (CPhysicsMesh).
// Callees (PDB names, catalogue labels agree): GetMeshDataFromFileData 0x00A6CC10, GetHelperDataFromFileData 0x00A6D0E0,
//   CalculateNavigationLineInfo 0x00A74360, CalculateBoundingInfo 0x00A6C640, CIPhysicsFacesSegmentBase::Create(const
//   CArray<C3DTriangle2>&, const CArray<C3DVector>&) 0x00A86CD0 (`__fastcall`), CCountedPointer<const
//   CIPhysicsFacesSegmentBase>::Reset 0x00A6E9A0, CalculateCentreOfGravity 0x00A6C890, GetContainmentDataFromFileData 0x00A6D670.
// Layout: Ego_r.pdb CPhysicsMesh (0xDC) with retail 12-byte CArrays and 0x10-byte CVectorMaps (retail 0xC0): base word +4,
//   ReferenceCount +8, NavigationLineListInfo +0x0C, HelperPoints +0x10, DummyObjects +0x20, TotalFaceIndices +0x30,
//   TotalPoints +0x3C, NavigationLines +0x48, NavigationContainmentVolumes +0x54, ContainmentVolumes +0x64,
//   BoundingSphere +0x74, BoundingBox +0x84, BoundingCircle +0x9C, CentreOfGravity +0xA8, RootSegment +0xB4, MemoryPool +0xBC.
// Shape: CArrays are STLport vectors (`_Vector_base` + `_STLP_alloc_proxy` from an `allocator()` temporary: that places
//   `push edi` and the two `lea` before the 0x61/0x64 stores like retail); C3DTriangle2 is 6 bytes (`imul` with no `sar`);
//   the private PDB CalculateSegmentation is inline (`if (TotalFaceIndices.size() > 60) RootSegment.Reset(Create(...))`).
class C3DMeshFile;
class CMovableResourceMemoryPool;
class C3DTriangle2 { public: unsigned short Index[3]; };   // 6 bytes (the size() divide is by 6)
#include "engine/C3DVector.h"
class C2DLineF;
class C3DHelperPoint; class C3DDummyObject; class C3DMeshVolume;

template <class T> struct CAllocator {                 // STLport allocator<T>: empty
    CAllocator() {}
};
template <class T> struct CAllocProxy : CAllocator<T> {  // STLport _STLP_alloc_proxy<T*, T, allocator<T> >
    T* _M_data;
    CAllocProxy(const CAllocator<T>& alloc, T* p) : CAllocator<T>(alloc), _M_data(p) {}
};
template <class T> struct CVectorBase {                // STLport _Vector_base<T, allocator<T> >
    T*             _M_start;
    T*             _M_finish;
    CAllocProxy<T> _M_end_of_storage;
    CVectorBase(const CAllocator<T>& alloc) : _M_start(0), _M_finish(0), _M_end_of_storage(alloc, 0) {}
};
template <class T> class CArray : public CVectorBase<T> { public:    // CArray<T>: an STLport vector, retail 12 bytes
    CArray() : CVectorBase<T>(CAllocator<T>()) {}
    unsigned long size() const { return this->_M_finish - this->_M_start; }
};
template <class K, class V> class CVectorMap { public:         // retail 0x10 bytes
    CArray<void*>  Vector;
    unsigned char  Compare;
    bool           Dirty;
    CVectorMap() : Dirty(false) {}
};
class C3DBoundingSphere { public:
    long Centre[3];
    long Radius;
    C3DBoundingSphere() { Centre[0] = 0; Centre[1] = 0; Centre[2] = 0; Radius = 0; }
};
class C3DBoundingBox { public: C3DVector Min, Max; };
class CCircle { public: float X, Y, Radius; };

class CIPhysicsFacesSegmentBase {
public:
    static const CIPhysicsFacesSegmentBase* __fastcall Create(const CArray<C3DTriangle2>& faces, const CArray<C3DVector>& points);   // 0x00A86CD0
};
// Ruling R4b, one hop (link-first group 2, LF6): retail stores the deleter home 0x00A6DD80 (Ego_r ?DeleteData@?$CCountedPointer@$$CBVCIPhysicsFacesSegmentBase@@@@SIXPAX@Z)
// from Reset 0x00A6E9A0, which this row calls; this TU only declares the deleter, so it emits no differing copy of it.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"

class CIVCountedBase {                                  // intrusive counted base: vptr + the +4 word
public:
    virtual ~CIVCountedBase();
    long BaseCount;                                     // +0x04
    CIVCountedBase() : BaseCount(1) {}
};

class CPhysicsMesh : public CIVCountedBase {            // vtable 0x0129DC68
public:
    unsigned long                                ReferenceCount;               // +0x08
    bool                                         NavigationLineListInfo;       // +0x0c
    CVectorMap<long, C3DHelperPoint>             HelperPoints;                 // +0x10
    CVectorMap<long, C3DDummyObject>             DummyObjects;                 // +0x20
    CArray<C3DTriangle2>                         TotalFaceIndices;             // +0x30
    CArray<C3DVector>                            TotalPoints;                  // +0x3c
    CArray<CArray<C2DLineF> >                    NavigationLines;              // +0x48
    CVectorMap<long, C3DMeshVolume>              NavigationContainmentVolumes; // +0x54
    CVectorMap<long, C3DMeshVolume>              ContainmentVolumes;           // +0x64
    C3DBoundingSphere                            BoundingSphere;               // +0x74
    C3DBoundingBox                               BoundingBox;                  // +0x84
    CCircle                                      BoundingCircle;               // +0x9c
    C3DVector                                    CentreOfGravity;              // +0xa8
    CCountedPointer<const CIPhysicsFacesSegmentBase> RootSegment;              // +0xb4
    CMovableResourceMemoryPool*                  MemoryPool;                   // +0xbc
    CPhysicsMesh(const C3DMeshFile& file, CMovableResourceMemoryPool* pool);
    virtual ~CPhysicsMesh();
    private:
    void GetMeshDataFromFileData(const C3DMeshFile& file);
    public:
          // 0x00A6CC10
    private:
    void GetHelperDataFromFileData(const C3DMeshFile& file);
    public:
        // 0x00A6D0E0
    private:
    void CalculateNavigationLineInfo();
    public:
                             // 0x00A74360
private:
    void CalculateBoundingInfo();                                   // 0x00A6C640 ?CalculateBoundingInfo@CPhysicsMesh@@AAEXXZ (Ego_r + FableWin, private; NF93 q11326)
public:
    private:
    void CalculateCentreOfGravity();
    public:
                                // 0x00A6C890
    private: void GetContainmentDataFromFileData(const C3DMeshFile& file); public:   // 0x00A6D670   // naming step 3: ?GetContainmentDataFromFileData@CPhysicsMesh@@AAEXABVC3DMeshFile@@@Z (PDB access/const)
    void CalculateSegmentation()
    {
        if (TotalFaceIndices.size() > 60)
            RootSegment.Reset(CIPhysicsFacesSegmentBase::Create(TotalFaceIndices, TotalPoints));
    }
};

CPhysicsMesh::CPhysicsMesh(const C3DMeshFile& file, CMovableResourceMemoryPool* pool)
    : ReferenceCount(1)
{
    NavigationLineListInfo = false;
    MemoryPool = pool;
    GetMeshDataFromFileData(file);
    GetHelperDataFromFileData(file);
    CalculateNavigationLineInfo();
    CalculateBoundingInfo();
    CalculateSegmentation();
    CalculateCentreOfGravity();
    GetContainmentDataFromFileData(file);
}