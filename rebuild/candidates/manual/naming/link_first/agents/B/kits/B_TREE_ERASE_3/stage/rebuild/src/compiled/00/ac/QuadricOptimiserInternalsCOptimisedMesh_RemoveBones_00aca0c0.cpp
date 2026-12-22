// 00aca0c0 QuadricOptimiserInternals::COptimisedMesh::RemoveBones
// Leaf: ?RemoveBones@COptimisedMesh@QuadricOptimiserInternals@@UAEXABV?$set@VCCharString@@U?$less@VCCharString@@@std@@V?$allocator@VCCharString@@@3@@std@@@Z
// Flags:
#include <stdlib.h>
#include "rebuild_abi.h"
class CCharStringData;class CCharString{protected:CCharStringData*PStringData;public:CCharString();CCharString(const CCharString&);~CCharString();CCharString GetAsLowerCase()const;bool operator<(const CCharString&)const;
#ifdef PASS9_TEST
friend int ::main();
#endif
};

// The STLport containers come from the shared header; map operator[] and the set tree's _M_find are called out of line.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY
#define FABLE_RETAIL_STLP_MAP_EMPTY
#define FABLE_RETAIL_STLP_SET_EMPTY
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_SET_FIND
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_TREE_ULONG_ULONG_SIZE_OWNER_PASS26    // _M_erase and clear copies as 0x0042FE07 / 0x00430046
#define FABLE_RETAIL_STLP_TREE_ULONG_ULONG_DTOR_SIZE_OWNER    // ~_Rb_tree copy as 0x004301F3
#include "stlport/fable_map.h"
template<class T>class CArray:public std::vector<T>{};
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy
class CBaseClassNonCopyable:public CBaseClass{CBaseClassNonCopyable(const CBaseClassNonCopyable&);const CBaseClassNonCopyable&operator=(const CBaseClassNonCopyable&);protected:CBaseClassNonCopyable();virtual ~CBaseClassNonCopyable();};class C3DMeshFile;class C3DOptimisedMeshBase:public CBaseClassNonCopyable{public:virtual ~C3DOptimisedMeshBase();virtual void RemoveBones(const std::set<CCharString>&)=0;virtual void CopyTo(C3DMeshFile&)=0;};
class CCPPointerInfo;template<class T>class CCountedPointer{public:T*Data;CCPPointerInfo*Info;T*operator->()const{return Data;}};
// Layout: native mesh16 with public SubMeshes at4, submesh24 with Primitives0/Bones12, bone16. Primitive receiver state is132 opaque unread bytes; no full donor-layout claim.
namespace QuadricOptimiserInternals{class COptimisedPrimitive{unsigned char unread[132];public:void RemapGroups(const std::map<unsigned long,unsigned long>&);};class COptimisedBone{public:CCharString BoneName;long Parent;bool Remapped;long NewIndex;};class COptimisedSubMesh{public:CArray<CCountedPointer<COptimisedPrimitive> >Primitives;CArray<COptimisedBone>Bones;};class COptimisedMesh:public C3DOptimisedMeshBase{public:CArray<COptimisedSubMesh>SubMeshes;virtual void RemoveBones(const std::set<CCharString>&);virtual void CopyTo(C3DMeshFile&);};
void COptimisedMesh::RemoveBones(const std::set<CCharString>&removed){for(unsigned long i=0;i<SubMeshes.size();++i){COptimisedSubMesh&sub=SubMeshes[i];std::map<unsigned long,unsigned long>mapping;for(unsigned long j=0;j<sub.Bones.size();++j){COptimisedBone&bone=sub.Bones[j];if(bone.Parent!=-1){COptimisedBone&parent=sub.Bones[bone.Parent];if(parent.Remapped){bone.NewIndex=parent.NewIndex;bone.Remapped=true;}else if(removed.find(bone.BoneName.GetAsLowerCase())!=removed.end()){bone.NewIndex=bone.Parent;bone.Remapped=true;}if(bone.Remapped)mapping[j]=bone.NewIndex;}}if(!mapping.empty())for(unsigned long j=0;j<sub.Primitives.size();++j)sub.Primitives[j]->RemapGroups(mapping);}}
}
FABLE_STATIC_ASSERT(sizeof(QuadricOptimiserInternals::COptimisedMesh)==16);FABLE_STATIC_ASSERT(sizeof(QuadricOptimiserInternals::COptimisedSubMesh)==24);FABLE_STATIC_ASSERT(sizeof(QuadricOptimiserInternals::COptimisedBone)==16);
