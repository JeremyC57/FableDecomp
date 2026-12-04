#ifndef FABLE_MESH_COPY_PASS_PATTERN
#define FABLE_MESH_COPY_PASS_PATTERN "00a2b030_TEST PASS"
#endif
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_C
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


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
static unsigned deletes, madeData, expectedOwners;
void CIVCountedPointeeBase::Delete() const { ++deletes; delete this; }
CMeshDataBankEntry::CMeshDataBankEntry(unsigned long index,CMeshDataBank* bank) : Bank(bank),Index(index) {}
inline CMeshDataBankEntry::~CMeshDataBankEntry() {}
void CMeshDataBankEntry::FreeDeviceSpecificResources() { abort(); }
C3DMeshInfo::C3DMeshInfo(unsigned long,unsigned long index,CMeshDataBank* bank) : CMeshDataBankEntry(index,bank) {
    if(index%3) { CMeshData* data=new CMeshData; data->IVRefCount=1; MeshData.Reset(data); ++madeData; }
    PhysicsMeshIndex=index;
    SafeBoundingRadius=0.25f+index;
    BoundingSphere.SetRadius(15.25f+index);
    for (unsigned k=0;k<4;++k) {
        LODErrors[k]=0.125f+index+k;
        LODDataSizes[k]=0x87650000UL+index+k;
    }
}
C3DMeshInfo::~C3DMeshInfo() {}
unsigned long C3DMeshInfo::Sizeof() const { abort(); return 0; }
void C3DMeshInfo::Reset() { abort(); }
void C3DMeshInfo::FreeDeviceSpecificResources() {
    const unsigned index=GetIndex();
    if(index%3) {
        if(MeshData.IsNull() || MeshData->IVRefCount!=expectedOwners) abort();
    } else if(!MeshData.IsNull()) abort();
    if(PhysicsMeshIndex!=(long)index || SafeBoundingRadius!=0.25f+index) abort();
    for(unsigned k=0;k<4;++k) {
        if(LODErrors[k]!=0.125f+index+k || LODDataSizes[k]!=0x87650000UL+index+k) abort();
    }
}
class MeshVectorFixture : public std::vector<C3DMeshInfo> {
public:
    C3DMeshInfo* AllocateCopies(unsigned capacity,C3DMeshInfo* begin,C3DMeshInfo* end) {
        return _M_allocate_and_copy(capacity,begin,end);
    }
};
int main() {
    MeshVectorFixture buffer;
    unsigned cases=0;
    for(unsigned count=0;count<=24;++count) {
        for(unsigned extra=1;extra<=4;++extra) {
            const unsigned capacity=count+extra;
            std::allocator<C3DMeshInfo> alloc;
            C3DMeshInfo* source=alloc.allocate(capacity);
            for(unsigned j=0;j<count;++j) new (source+j) C3DMeshInfo(1,count+j,0);
            C3DMeshInfo* copied=buffer.AllocateCopies(capacity,source,source+count);
            if(!copied || copied==source)return 1;
            expectedOwners=2;
            for(unsigned j=0;j<count;++j) {
                if(copied[j].GetIndex()!=count+j) return 2;
                copied[j].FreeDeviceSpecificResources();
                source[j].FreeDeviceSpecificResources();
            }
            for(unsigned j=0;j<count;++j) copied[j].~C3DMeshInfo();
            alloc.deallocate(copied,capacity);
            expectedOwners=1;
            for(unsigned j=0;j<count;++j) {source[j].FreeDeviceSpecificResources();source[j].~C3DMeshInfo();}
            alloc.deallocate(source,capacity);
            if(madeData!=deletes) return 3;
            ++cases;
        }
    }
    printf("PASS %u allocation ranges and counted mesh copies\n",cases);
    puts(FABLE_MESH_COPY_PASS_PATTERN);
    return 0;
}
