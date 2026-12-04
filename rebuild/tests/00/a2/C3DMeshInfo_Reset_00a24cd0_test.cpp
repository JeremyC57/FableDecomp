#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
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


#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned deletes;
static const CIVCountedPointeeBase* expectedDeletion;
void CIVCountedPointeeBase::Delete() const {
    if (this != expectedDeletion) abort();
    ++deletes;
}
CMeshDataBankEntry::CMeshDataBankEntry(unsigned long index, CMeshDataBank* bank)
    : Bank(bank), Index(index) {}
CMeshDataBankEntry::~CMeshDataBankEntry() {}
void CMeshDataBankEntry::FreeDeviceSpecificResources() { abort(); }
C3DMeshInfo::C3DMeshInfo(unsigned long, unsigned long index, CMeshDataBank* bank)
    : CMeshDataBankEntry(index, bank) {}
C3DMeshInfo::~C3DMeshInfo() {}
unsigned long C3DMeshInfo::Sizeof() const { abort(); return 0; }

// Only the fixture defines this boundary member, giving it normal private access.
// The separately compiled retail Reset must satisfy both direct calls.
void C3DMeshInfo::FreeDeviceSpecificResources() {
    const unsigned trial=GetIndex();
    const unsigned count=trial%3;
    CMeshData data;
    data.IVRefCount=count;
    MeshData.Reset(count ? &data : 0);
    expectedDeletion=&data;
    deletes=0;
    BoundingSphere.SetRadius(17.0f+trial);
    SafeBoundingRadius=trial+4.5f;
    PhysicsMeshIndex=trial+7;
    for (unsigned i=0;i<4;++i) {
        LODErrors[i]=float(trial+i)+0.25f;
        LODDataSizes[i]=0xdead0000UL+trial+i;
    }
    unsigned char expected[sizeof(*this)];
    memcpy(expected,this,sizeof(expected));
    // These offsets are independently established by both debug layouts.
    memset(expected+0x0c,0,4);
    const float radius=-1.0f;
    const long invalid=-1;
    memcpy(expected+0x34,&radius,sizeof(radius));
    memcpy(expected+0x3c,&invalid,sizeof(invalid));
    memset(expected+0x40,0,32);
    for (unsigned pass=0;pass<2;++pass) {
        C3DMeshInfo::Reset();
        if (!MeshData.IsNull() || SafeBoundingRadius!=trial+4.5f ||
            PhysicsMeshIndex!=-1 || GetIndex()!=trial || memcmp(this,expected,sizeof(expected)) ||
            deletes!=(count==1) || data.IVRefCount!=(count?count-1:0)) {
            fprintf(stderr,"reset mismatch trial %u pass %u deletes %u refs %lu\n",trial,pass,deletes,(unsigned long)data.IVRefCount);
            for (unsigned j=0;j<sizeof(expected);++j) if (((unsigned char*)this)[j]!=expected[j])
                fprintf(stderr,"offset %u expected %u got %u\n",j,expected[j],((unsigned char*)this)[j]);
            abort();
        }
    }
    expectedDeletion=0;
}
int main() {
    for (unsigned i=0;i<180;++i) {
        C3DMeshInfo mesh(1,i,0);
        mesh.FreeDeviceSpecificResources();
    }
    puts("00a24cd0_TEST PASS 180 real shared-header objects reset twice");
    return 0;
}
