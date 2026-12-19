// CLocalDetailPrimitiveRepeatedMesh::RelocateData(long,void*,void*,long) -- relocate first matching data range and refresh primitive
// Native 0x00BF9CC0 length240; descriptor POD104, handle+58.
#include "fable_compiler.h"
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_UPDATEREPEATED   // UpdateRepeatedStaticMesh 0x00B31FE0 (Ego_r.pdb + FableWin.pdb; LF3 2026-12-19)
#include "engine/CEnginePrimitiveRenderer.h"
#define CMovableResource CMovableResourceDonor
#include "engine/CMovableResource.h"
#undef CMovableResource
#define CIVCountedPointeeBase CIVCountedPointeeBaseDonor
#include "engine/CIVCountedPointeeBase.h"
#undef CIVCountedPointeeBase
#define CEnginePersistentPrimitiveBase CEnginePersistentPrimitiveBaseDonor
#include "engine/CEnginePersistentPrimitiveBase.h"
#undef CEnginePersistentPrimitiveBase
namespace std { template<class T> struct less; template<class T> class allocator; template<class A,class B> struct pair; template<class K,class V,class C,class A> class map; }
enum EEnginePrimitiveStatIndex { PrimitiveStatCount = 0 };
typedef std::map<unsigned long,unsigned long,std::less<unsigned long>,std::allocator<std::pair<const unsigned long,unsigned long> > > PrimitiveStatsMap;
class CEnginePrimitiveHandle;
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
class CIVCountedPointeeBase { public:
 virtual ~CIVCountedPointeeBase();
 virtual void Delete() const; // 0x0042D930
 unsigned long IVRefCount;
 void DecRef(){--IVRefCount;}
 long GetRefCount()const{return IVRefCount;}
 FABLE_FORCEINLINE void RemoveReference(){DecRef();if(GetRefCount()==0)Delete();}
};
class CEnginePersistentPrimitiveBase : public CIVCountedPointeeBase { public:
 long Type;
 virtual void CollectStats(PrimitiveStatsMap&,EEnginePrimitiveStatIndex,unsigned long) const = 0; // genuine pure slot2 (fablewin PDB)
 virtual void NotifyReleased(const CEnginePrimitiveHandle&); // slot3 0x00B8FFC0
 virtual bool WasRendered() const; // slot4 0x00B8FFD0
};
struct CIVPrimitivePointer {
 CEnginePersistentPrimitiveBase* Object;
 CIVPrimitivePointer():Object(0){} // native handle default ctor0041BE50
 CIVPrimitivePointer(const CIVPrimitivePointer& r):Object(r.Object){if(Object)++Object->IVRefCount;} // PDB counted-pointer copy

 unsigned long GetRefCount()const{return Object?Object->GetRefCount():0;}
 CEnginePersistentPrimitiveBase*operator->()const{return Object;}
 FABLE_FORCEINLINE void Clear() { if(Object) { Object->RemoveReference(); Object=0; } }
 FABLE_FORCEINLINE ~CIVPrimitivePointer() { Clear(); }
 FABLE_FORCEINLINE CIVPrimitivePointer& operator=(const CIVPrimitivePointer& r) { if(Object!=r.Object) { Clear(); Object=r.Object; if(Object) ++Object->IVRefCount; } return *this; }
};
class CEnginePrimitiveHandle : public CBaseClass { public:
 CIVPrimitivePointer Data;
 FABLE_FORCEINLINE void Clear() { if(Data.GetRefCount()==1) Data->NotifyReleased(*this); Data.Clear(); Data.Object=0; }
 FABLE_FORCEINLINE CEnginePrimitiveHandle& operator=(const CEnginePrimitiveHandle& r) { Clear(); Data=r.Data; return *this; }
 FABLE_FORCEINLINE virtual ~CEnginePrimitiveHandle() { Clear(); }
}; // actual vtable 0x0122F598
class CMovableResource { public:
 virtual ~CMovableResource() {} // 0x0129B860
 virtual void RelocateData(long,void*,void*,long)=0;
 virtual bool CanRelocateData(long) const;
 virtual unsigned long Verify() const;
};
class CEngineCamera; class CLocalDetailObjectCollectionType; class CDataInputStream;
enum LOCAL_DETAIL_PRIMITIVE_TYPE { LocalDetailPrimitiveUnspecified = 0 };
// Native VTs contain ten slots; donor's extra virtual APIs are not projected.
struct __declspec(novtable) CLocalDetailPrimitiveBase : CMovableResource {
 virtual void RenderUpdate(const CEngineCamera&,bool,unsigned long,const CLocalDetailObjectCollectionType*,float);
 virtual void AddObjectsToPrimitiveRenderer()=0;
 virtual bool NeedsRenderUpdate();
 virtual void OnPostRelocation();
 virtual bool Load(CDataInputStream&)=0;
 virtual LOCAL_DETAIL_PRIMITIVE_TYPE GetType()const=0;
 virtual bool CanRelocateData(long) const; // native 0x00BF9A80

 CLocalDetailPrimitiveBase* Next;
 float BoundingBox[6]; float BoundingSphere[4];
 void* Type; void* Map;
};
class C4DVector { public: float X,Y,Z,W; };
struct CSubsectionElement;
namespace NEnginePrimitiveManagerRepeatedStaticMeshes { struct CAddMeshDesc {
 void* MeshInfo; float MaxScale; float* VectorNormals; long ObjectCount;
 CSubsectionElement* SubSections; float BoundingBox[6], BoundingSphere[4];
 float FadeDist[2]; C4DVector *ObjectOffsets,*ObjectMatricies;
 unsigned long EnginePrimitiveFlags; long AlphaRef; float AlphaMipBias;
 bool Persistent; unsigned long EPFFlags; unsigned char* WindDelayArray; float WindScaleFactor;
}; } using NEnginePrimitiveManagerRepeatedStaticMeshes::CAddMeshDesc;
struct CAddPrimitiveDesc {
 float BoundingSphere[4], BoundingBox[6]; float MaxScale; void* Mesh;
 float FadeDist[2],FadeInStart,FadeInEnd; void* ObjectEnts; long ObjectCount,AlphaRef; bool Persistent;
};
struct CLocalDetailRenderer : CEnginePrimitiveRenderer {
 CEnginePrimitiveHandle AddRepeatedStaticMesh(const CAddMeshDesc&); // 0x00B32F70
 CEnginePrimitiveHandle AddRepeatedZSprite(const CAddPrimitiveDesc&); // 0x00B32FF0
 // UpdateRepeatedStaticMesh 0x00B31FE0: the shared header's CEnginePrimitiveRenderer member (LF3 link-first, 2026-12-19; was declared on this view)
};
class CEnginePrimitiveRenderer;
namespace NEngineInternal { extern CEnginePrimitiveRenderer* GPPrimitiveRenderer; }   // 0x01436E80 (the engine's primitive-renderer component; Codex name fix 2026-11-10)
// The members read here are modelled by the local CLocalDetailRenderer view of that object (name debt: the shared
// engine/CEnginePrimitiveRenderer.h retail branch).
struct CLocalDetailPrimitiveRepeatedMesh : CLocalDetailPrimitiveBase {
 float MaxObjectScale; long ObjectCount,SubSectionsCount;
 CSubsectionElement* SubSections; C4DVector *ObjectMatricies,*ObjectOffsets;
 unsigned char* WindDelayArray; float* LandscapeNormalArray; CEnginePrimitiveHandle PrimitiveHandle;
 private: CAddMeshDesc SetupPrimitiveDesc(); public: // 0x00BF9BC0 private PDB spelling (namespaced CAddMeshDesc; LF3 2026-12-19)
 virtual void AddObjectsToPrimitiveRenderer();
 virtual void RelocateData(long unused,void* oldBase,void* newBase,long size);
 virtual void OnPostRelocation(); // 0x00BF9B40
 virtual bool Load(CDataInputStream&); // 0x00BFA2A0
 virtual LOCAL_DETAIL_PRIMITIVE_TYPE GetType()const; // 0x00BFBB90

};
struct CLocalDetailPrimitiveMeshZSpriteBatch : CLocalDetailPrimitiveBase {
 class CObject { public: float Matrix[12],Scale,BoundingSphere[4]; CEnginePrimitiveHandle PrimitiveHandle; ~CObject(); }; // 0x00BFBBF0
 CObject* Objects; void* ZSpriteEntries; long ObjectCount; bool HasMeshPrimitiveHandles;
 CEnginePrimitiveHandle ZSpriteHandle;
 CAddPrimitiveDesc SetupPrimitiveDesc(); // 0x00BF9FA0
 virtual void AddObjectsToPrimitiveRenderer();
 virtual ~CLocalDetailPrimitiveMeshZSpriteBatch();
 virtual void RelocateData(long,void*,void*,long); // 0x00BFA8A0
 virtual void RenderUpdate(const CEngineCamera&,bool,unsigned long,const CLocalDetailObjectCollectionType*,float); // BFAD90
 virtual bool NeedsRenderUpdate(); // 0x00BFBBA0
 virtual void OnPostRelocation(); // 0x00BF9B90
 virtual bool Load(CDataInputStream&); // 0x00BFB210
 virtual LOCAL_DETAIL_PRIMITIVE_TYPE GetType()const; // 0x00BFBBB0

};

// Native assertions retained in self-contained fixtures; host uses full-width members.
#ifdef _MSC_VER
FABLE_STATIC_ASSERT(sizeof(CMovableResource)==sizeof(CMovableResourceDonor));
FABLE_STATIC_ASSERT(sizeof(CIVCountedPointeeBase)==sizeof(CIVCountedPointeeBaseDonor));
FABLE_STATIC_ASSERT(sizeof(CEnginePersistentPrimitiveBase)==sizeof(CEnginePersistentPrimitiveBaseDonor));
FABLE_STATIC_ASSERT(offsetof(CIVCountedPointeeBase,IVRefCount)==4);
FABLE_STATIC_ASSERT(offsetof(CEnginePersistentPrimitiveBase,Type)==8);
FABLE_STATIC_ASSERT(sizeof(CEnginePrimitiveHandle)==8);
FABLE_STATIC_ASSERT(sizeof(CLocalDetailPrimitiveBase)==0x38);
FABLE_STATIC_ASSERT(sizeof(CLocalDetailPrimitiveRepeatedMesh)==0x60);
FABLE_STATIC_ASSERT(offsetof(CLocalDetailPrimitiveRepeatedMesh,PrimitiveHandle)==0x58);
FABLE_STATIC_ASSERT(sizeof(CLocalDetailPrimitiveMeshZSpriteBatch)==0x50);
FABLE_STATIC_ASSERT(offsetof(CLocalDetailPrimitiveMeshZSpriteBatch,ZSpriteHandle)==0x48);
FABLE_STATIC_ASSERT(sizeof(CLocalDetailPrimitiveMeshZSpriteBatch::CObject)==0x4c);
FABLE_STATIC_ASSERT(sizeof(CAddMeshDesc)==104);
FABLE_STATIC_ASSERT(sizeof(CAddPrimitiveDesc)==80);
typedef void (CLocalDetailPrimitiveRepeatedMesh::*LocalDetailAddPMF)();
FABLE_STATIC_ASSERT(sizeof(LocalDetailAddPMF)==4);
#endif

extern bool __fastcall IsObjectOffsetsInRange(C4DVector**,void*,long); // 0x00BFB750
// Native pointer arithmetic preserves full host width in fixtures.
template<class T> FABLE_FORCEINLINE bool IsInRange(T* p,void* base,long size) { return p && (size_t)p >= (size_t)base && (size_t)p < size+(size_t)base; }
template<class T> FABLE_FORCEINLINE void Relocate(T*& p,void* oldBase,void* newBase) { if(p) p=(T*)((size_t)p-(size_t)oldBase+(size_t)newBase); }
void CLocalDetailPrimitiveRepeatedMesh::RelocateData(long,void* oldBase,void* newBase,long size)
{
 if(IsInRange(WindDelayArray,oldBase,size)) Relocate(WindDelayArray,oldBase,newBase);
 else if(IsInRange(LandscapeNormalArray,oldBase,size)) Relocate(LandscapeNormalArray,oldBase,newBase);
 else if(IsInRange(SubSections,oldBase,size)) Relocate(SubSections,oldBase,newBase);
 else if(IsInRange(ObjectMatricies,oldBase,size)) Relocate(ObjectMatricies,oldBase,newBase);
 else if(IsObjectOffsetsInRange(&ObjectOffsets,oldBase,size)) Relocate(ObjectOffsets,oldBase,newBase);
 CAddMeshDesc desc=SetupPrimitiveDesc();
 ((CLocalDetailRenderer*)NEngineInternal::GPPrimitiveRenderer)->UpdateRepeatedStaticMesh(PrimitiveHandle,desc);
}