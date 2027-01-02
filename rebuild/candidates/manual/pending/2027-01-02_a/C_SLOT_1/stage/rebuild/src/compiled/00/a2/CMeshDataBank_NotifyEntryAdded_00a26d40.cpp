// Leaf: ?NotifyEntryAdded@CMeshDataBank@@MAEXKKABV?$CArray@D@@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_CRESOURCE_RESOURCELIST
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CMESHDATABANK_CTOR
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_INITIALISEENTRY_PASS27
#define FABLE_RETAIL_C3DANIMATIONINFO
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGBOX
#define FABLE_RETAIL_LOCAL_DETAIL_MESH_CTOR_PASS29
#define FABLE_RETAIL_C3DMESHINFO_RESET
#define FABLE_RETAIL_C3DMESHINFO_RTTI_DECLS
#define FABLE_RETAIL_MESH_BOOTSTRAP_BOUNDS_PASS28
#define FABLE_RETAIL_C3DMESHINFO_DETAILLEVEL
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_ISNULL
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_COUNT
#define FABLE_RETAIL_CMESHDATABANK_NOTIFY_ENTRY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_C3DMESHINFO_DESTRUCTOR
#include "engine/CMeshDataBank.h"
#include "engine/C3DMeshInfo.h"
#include "engine/C3DAnimationInfo.h"
#include "engine/CPhysicsMeshInfo.h"

inline CMeshDataBankEntry::CMeshDataBankEntry(unsigned long index, CMeshDataBank* bank)
    : Bank(bank), Index(index)
{
}

inline C3DMeshInfo::C3DMeshInfo(unsigned long, unsigned long index, CMeshDataBank* bank)
    : CMeshDataBankEntry(index, bank)
{
    BoundingSphere.SetRadius(-1.0f);
    PhysicsMeshIndex = -1;
}

inline CPhysicsMeshInfo::CPhysicsMeshInfo(unsigned long, unsigned long index, CMeshDataBank* bank)
    : CMeshDataBankEntry(index, bank)
{
}

inline C3DAnimationInfo::C3DAnimationInfo(unsigned long, unsigned long index, CMeshDataBank* bank)
    : CMeshDataBankEntry(index, bank)
{
}

inline CMeshDataBankEntry::~CMeshDataBankEntry()
{
}

inline CPhysicsMeshInfo::~CPhysicsMeshInfo()
{
}

inline CMeshDataBankEntry::CMeshDataBankEntry(const CMeshDataBankEntry& other)
    : Bank(other.Bank), Index(other.Index)
{
}

inline C3DAnimationInfo::C3DAnimationInfo(const C3DAnimationInfo& other)
    : CMeshDataBankEntry(other), Data(other.Data), Duration(other.Duration),
      NonLoopingDuration(other.NonLoopingDuration), MovementVector(other.MovementVector), Rotation(other.Rotation)
{
}


#include "engine/CBankFileDataTypeCount.h"

void CMeshDataBank::NotifyBankSize(unsigned long entryCount, const CArray<CBankFileDataTypeCount>& counts)
{
    MeshesAndAnimations.resize(entryCount, 0);
    if (IsReadOnly()) {
        unsigned long meshes=0, physics=0, animations=0;
        for (unsigned long i=0; i<counts.size(); ++i) {
            unsigned long type = counts[i].DataType;
            unsigned long count = counts[i].Count;
            if (IsRenderMesh(type)) meshes+=count;
            else if (IsPhysicsMesh(type)) physics+=count;
            else if (IsAnimation(type)) animations+=count;
        }
        MeshInfoBuffer.reserve(meshes);
        PhysicsMeshInfoBuffer.reserve(physics);
        AnimationInfoBuffer.reserve(animations);
    }
}
void CMeshDataBank::NotifyEntryAdded(unsigned long type, unsigned long index, const CArray<char>& data)
{
    if (index >= MeshesAndAnimations.size()) {
        do {
            MeshesAndAnimations.push_back(0);
        } while (index >= MeshesAndAnimations.size());
    }
    CMeshDataBankEntry* entry = 0;
    if (IsReadOnly()) {
        if (IsRenderMesh(type)) {
            MeshInfoBuffer.push_back(C3DMeshInfo(type, index, this));
            entry = &MeshInfoBuffer.back();
        } else if (IsPhysicsMesh(type)) {
            PhysicsMeshInfoBuffer.push_back(CPhysicsMeshInfo(type, index, this));
            entry = &PhysicsMeshInfoBuffer.back();
        } else if (IsAnimation(type)) {
            AnimationInfoBuffer.push_back(C3DAnimationInfo(type, index, this));
            entry = &AnimationInfoBuffer.back();
        }
    } else {
        DynamicInfoBuffer.resize(
            DynamicInfoBuffer.size() > index + 1 ? DynamicInfoBuffer.size() : index + 1,
            CCountedPointer<CMeshDataBankEntry>());
        CCountedPointer<CMeshDataBankEntry>& slot = DynamicInfoBuffer[index];
        if (IsRenderMesh(type))
            slot.Reset(new C3DMeshInfo(type, index, this));
        else if (IsPhysicsMesh(type))
            slot.Reset(new CPhysicsMeshInfo(type, index, this));
        else if (IsAnimation(type))
            slot.Reset(new C3DAnimationInfo(type, index, this));
        entry = slot.Get();
    }
    MeshesAndAnimations[index] = entry;
    InitialiseEntry(type, index, data);
    CBankFile::NotifyEntryAdded(type, index, data);
}

namespace std {
template void vector<CCountedPointer<CMeshDataBankEntry> >::resize(size_type);
}
