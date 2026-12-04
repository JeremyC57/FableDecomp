#define FABLE_RETAIL_LOCAL_DETAIL_MESH_CTOR_PASS29
#define FABLE_RETAIL_C3DMESHINFO_DESTRUCTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_C3DMESHINFO_RESET
#define FABLE_RETAIL_C3DMESHINFO_RTTI_DECLS
#define FABLE_RETAIL_MESH_BOOTSTRAP_BOUNDS_PASS28
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGBOX
#define FABLE_RETAIL_C3DMESHINFO_DETAILLEVEL
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_ISNULL
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_COUNT
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CASTTOBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_CMESHDATABANKENTRY_LODINFO_FRIEND
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_CBANKFILE_ENTRYSYMBOL
#define FABLE_RETAIL_CMOVABLERESOURCEMEMORYPOOL
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CRESOURCE_RESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST_MAKEFREESPACE
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CBANKFILEASYNCDATA_SIZEOF
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_C3DMESHSTATS_DUMMYOBJECTS
#define FABLE_RETAIL_C3DMESHSTATS_MESHGENERATORS
#define FABLE_RETAIL_C3DMESH2_HELPERPOINTS
#define FABLE_RETAIL_C3DMESH2_BUILDMESH
#define FABLE_RETAIL_C3DMESHLODINFO
#define FABLE_RETAIL_C3DPRIMITIVE2_UPLOADBUFFERS
#define FABLE_RETAIL_CRESOURCE_SETRESOURCESIZE
#include "engine/C3DMeshLODInfo.h"
#include "engine/C3DMeshInfo.h"


#ifndef FABLE_MESH_CHECK_ADDRESS
#define FABLE_MESH_CHECK_ADDRESS 0x00a26170
#endif
#if FABLE_MESH_CHECK_ADDRESS != 0x00a24930
#include "../src/compiled/00/a2/C3DMeshInfo_C3DMeshInfo_00a24930.cpp"
#endif
#if FABLE_MESH_CHECK_ADDRESS != 0x00a26170
#include "../src/compiled/00/a2/C3DMeshInfo_Sizeof_00a26170.cpp"
#endif
#include <stdio.h>
#include <stdlib.h>
static unsigned deletes, clearedData, madeLods, madeData;
void CIVCountedPointeeBase::Delete() const { ++deletes; delete this; }
CMeshDataBankEntry::CMeshDataBankEntry(unsigned long index,CMeshDataBank* bank):Bank(bank),Index(index){}
#if FABLE_MESH_CHECK_ADDRESS == 0x00a24930
inline CMeshDataBankEntry::~CMeshDataBankEntry() {}
#endif
void CMeshDataBankEntry::FreeDeviceSpecificResources() { abort(); }
void C3DMeshInfo::FreeDeviceSpecificResources() { abort(); }
void C3DMeshInfo::Reset() { abort(); }
unsigned long C3DMesh2::Sizeof() const { abort(); return 0; }
unsigned long CBankFileAsyncData::Sizeof() const { abort(); return 0; }
CResource::CResource() : ResourceList(0), PrevResource(0), NextResource(0),
    ResourceSize(0), LastUsedFrame(0) { IVRefCount=1; }
CResource::~CResource() {}
bool CResource::UnloadResource() { abort(); return false; }
unsigned long CResource::GetUnloadableMemory() const { abort(); return 0; }
bool CResource::IsResourceLoaded() const { abort(); return false; }
void CResource::OnResourceLoaded() { abort(); }
bool CResource::CanAbortResourceLoad(long) const { abort(); return false; }
void CResource::OnResourceLoadAborted() { abort(); }
unsigned long CResource::GetDebugMemoryInUse() const { abort(); return 0; }
void CResource::ResetDebugMemoryInUse() { abort(); }

C3DMeshInfo::C3DMeshInfo(unsigned long mask,unsigned long index,CMeshDataBank* bank)
    : CMeshDataBankEntry(index,bank) {
    class ObservedData : public CMeshData {
    public:
        ~ObservedData() {
            for (unsigned j=0;j<4;++j) if(!LODMeshes[j].IsNull()) abort();
            ++clearedData;
        }
    };
    const unsigned limit=index%5;
    for(unsigned j=0;j<4;++j) LODDataSizes[j]=j<limit ? 0x81+j : 0;
    if(mask&1) {
        ObservedData* data=new ObservedData;
        data->IVRefCount=1;
        MeshData.Reset(data);
        ++madeData;
        for(unsigned j=0;j<4;++j) if(mask&(2u<<j)) {
            data->LODMeshes[j].Reset(new C3DMeshLODInfo);
            ++madeLods;
        }
        if(mask&32) {data->MeshStats.Reset(new C3DMeshLODInfo); ++madeLods;}
    }
}
int main() {
    unsigned cases=0;
    for(unsigned mask=0;mask<64;++mask) {
        for(unsigned count=0;count<=4;++count) {
            unsigned long expected=sizeof(C3DMeshInfo);
            if(mask&1) {
                expected+=4*(count+1);
                for(unsigned j=0;j<count;++j) if(mask&(2u<<j)) expected+=sizeof(C3DMeshLODInfo)+16;
                if(mask&32) expected+=sizeof(C3DMeshLODInfo)+16;
            }
            {
                C3DMeshInfo mesh(mask,count,0);
                if(mesh.Sizeof()!=expected || mesh.GetIndex()!=count) return 1;
            }
            if(clearedData!=madeData || deletes!=madeData+madeLods) return 2;
            ++cases;
        }
    }
    printf("PASS %u mesh lifetimes, sparse LOD sets and final release order\n",cases);
#if FABLE_MESH_CHECK_ADDRESS == 0x00a24930
    puts("00a24930_TEST PASS");
#elif FABLE_MESH_CHECK_ADDRESS == 0x00a26170
    puts("00a244e0_TEST PASS");
#endif
    return 0;
}
