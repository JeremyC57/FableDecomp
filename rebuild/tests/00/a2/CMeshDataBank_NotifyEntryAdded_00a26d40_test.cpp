#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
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


#include "engine/CDateAndTime.h"
#include "engine/CBankFileDataTypeCount.h"
#include <stdio.h>
#include <stdlib.h>

static const CBankFile* expectedBank;
static const CArray<char>* expectedData;
static unsigned long expectedType, expectedIndex;
static unsigned phase;

CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CBankFile::~CBankFile() {}
CBankFileAsync::~CBankFileAsync() {}
CMeshDataBank::CMeshDataBank() {}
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

CFailedAllocationHandler::~CFailedAllocationHandler() {}
CCharString::~CCharString() { abort(); }
namespace boost {
template<class T> scoped_ptr<T>::~scoped_ptr() { if (get()) abort(); }
template scoped_ptr<C3DAnimFileXLoader>::~scoped_ptr();
}
CResourceBank::CResourceBank() {}
CResourceBank::~CResourceBank() {}
CResourceList::~CResourceList() {}
bool CResourceList::HandleFailedAllocation(unsigned long) { abort(); }
unsigned long CMeshDataBank::GetDataFormatVersion() { abort(); }
unsigned long CMeshDataBank::Sizeof() const { abort(); }
void CMeshDataBank::InitialiseEntry(unsigned long,unsigned long,const CArray<char>&) { abort(); }
unsigned long CBankFile::AdjustUpdateEntries() { abort(); }
bool CBankFile::IsDiskFile(unsigned long,unsigned long) { abort(); }
void CBankFile::Update() { abort(); }
void CIVCountedPointeeBase::Delete() const { abort(); }
void CMeshDataBankEntry::FreeDeviceSpecificResources() { abort(); }
void C3DMeshInfo::FreeDeviceSpecificResources() { abort(); }
// The bank calls the following two external destructors on default resources.
inline CMeshDataBankEntry::~CMeshDataBankEntry() {}
C3DMeshInfo::~C3DMeshInfo() {
    if (!MeshData.IsNull()) abort();
}
C3DAnimationInfo::~C3DAnimationInfo() {
    if (!Data.IsNull()) abort();
}
void C3DMeshInfo::Reset() { abort(); }
void C3DAnimationInfo::Reset() { abort(); }
void CPhysicsMeshInfo::Reset() { abort(); }
unsigned long C3DMeshInfo::Sizeof() const { abort(); }
unsigned long C3DAnimationInfo::Sizeof() const { abort(); }
unsigned long CPhysicsMeshInfo::Sizeof() const { abort(); }
bool CBankFile::OpenReadOnly(const CCharString&, unsigned long) { abort(); }
void CBankFile::OpenReadWrite(const CCharString&, unsigned long, unsigned long) { abort(); }
bool CBankFile::OpenFileReadOnly(const CWideString&, unsigned long) { abort(); }
void CBankFile::OpenFileReadWrite(const CWideString&, unsigned long, unsigned long) { abort(); }
void CBankFile::Close() { abort(); }
void CBankFile::AddEntryMultipleFiles(const CCharString&, unsigned long, const CArray<CCharString>&, const CCountedPointer<CBankStateBlock>) { abort(); }
void CBankFile::NotifyBankSize(unsigned long, const CArray<CBankFileDataTypeCount>&) { abort(); }
void CBankFile::NotifyBankOpened() { abort(); }
void CBankFile::NotifyEntryAdded(unsigned long type, unsigned long index, const CArray<char>& data) {
    if (phase!=1 || this!=expectedBank || type!=expectedType || index!=expectedIndex || &data!=expectedData) abort();
    phase=2;
}
void CBankFile::NotifyEntryUpdated(unsigned long, unsigned long, const CArray<char>&) { abort(); }
void CBankFile::NotifyEntryRemoved(unsigned long) { abort(); }
void CBankFile::NotifyPostEntriesLoaded() { abort(); }
void CBankFile::PrepareDataForInclusion(unsigned long, const CArray<CCharString>&, unsigned long,
    const CCountedPointer<CBankStateBlock>, CDataOutputStream&, CDataOutputStream&) { abort(); }
CDateAndTime CBankFile::GetLastModifiedTime(const CCharString&) { abort(); }
CCharString CBankFile::GetEnumerationType(unsigned long) const { abort(); }

bool CBankFileAsync::OpenReadOnly(const CCharString&, unsigned long) { abort(); }
void CBankFileAsync::OpenReadWrite(const CCharString&, unsigned long, unsigned long) { abort(); }
bool CBankFileAsync::OpenFileReadOnly(const CWideString&, unsigned long) { abort(); }
void CBankFileAsync::OpenFileReadWrite(const CWideString&, unsigned long, unsigned long) { abort(); }
void CBankFileAsync::Close() { abort(); }

class TestBank : public CMeshDataBank {
public:
    void Reserve(unsigned long count, const CArray<CBankFileDataTypeCount>& entries) {
        CMeshDataBank::NotifyBankSize(count,entries);
    }
    void Add(unsigned long type, unsigned long index, const CArray<char>& data) {
        expectedBank=this;expectedType=type;expectedIndex=index;expectedData=&data;phase=0;
        CMeshDataBank::NotifyEntryAdded(type,index,data);
        if(phase!=2) abort();
    }
protected:
    void InitialiseEntry(unsigned long type, unsigned long index, const CArray<char>& data) {
        if(phase || type!=expectedType || index!=expectedIndex || &data!=expectedData) abort();
        if(MeshesAndAnimations.size()<=index) abort();
        if(type>=1 && type<=10 && (!MeshesAndAnimations[index] || MeshesAndAnimations[index]->GetIndex()!=index)) abort();
        phase=1;
    }
};
#ifndef FABLE_MESH_BANK_PASS_PATTERN
#define FABLE_MESH_BANK_PASS_PATTERN "00a26d40_TEST PASS"
#endif
int main() {
    for (unsigned trial=0; trial<80; ++trial) {
        TestBank bank;
        bank.ReadOnly=false;
        CArray<char> data;
        bank.Add(1,0,data);
        const CCountedPointer<CMeshDataBankEntry>& item=bank.DynamicInfoBuffer[0];
        unsigned long original=item.GetReferenceCount();
        if (!item.Get() || !original) return 30;
        std::vector<CCountedPointer<CMeshDataBankEntry> > copies;
        const unsigned length=1+trial%17;
        copies.resize(length);
        for (unsigned j=0; j<length; ++j) {
            if (copies[j].Get() || copies[j].GetReferenceCount()) return 31;
            copies[j]=item;
        }
        if (item.GetReferenceCount()!=original+length) return 32;
        copies.resize(2*length+3);
        for (unsigned j=0; j<copies.size(); ++j)
            if (copies[j].Get()!=(j<length ? item.Get() : 0)) return 33;
        if (item.GetReferenceCount()!=original+length) return 34;
        copies.resize(length/2);
        if (copies.size()!=length/2 || item.GetReferenceCount()!=original+length/2) return 35;
        copies.resize(0);
        if (copies.size() || item.GetReferenceCount()!=original) return 36;
    }
    puts("PASS_00a2de90 320 default resizes on live counted entries");

    for (unsigned mode=0;mode<2;++mode) {
        for (unsigned trial=0;trial<32;++trial) {
            TestBank bank;bank.ReadOnly=mode!=0;
            CArray<CBankFileDataTypeCount> counts;
            unsigned mesh=0,physics=0,animation=0;
            for(unsigned i=0;i<trial;++i) {
                CBankFileDataTypeCount c;c.DataType=(i*7+trial)%13;c.Count=(i+trial)%5;
                counts.push_back(c);
                if(c.DataType==3) physics+=c.Count;
                if(c.DataType==1||c.DataType==2||c.DataType==4||c.DataType==5) mesh+=c.Count;
                if(c.DataType>=6&&c.DataType<=10) animation+=c.Count;
            }
            bank.Reserve(trial*3,counts);
            if(bank.MeshesAndAnimations.size()!=trial*3 || bank.MeshInfoBuffer.size()
                    || bank.PhysicsMeshInfoBuffer.size() || bank.AnimationInfoBuffer.size()) return 9;
            if(bank.MeshInfoBuffer.capacity()!=(mode?mesh:0) || bank.PhysicsMeshInfoBuffer.capacity()!=(mode?physics:0)
                    || bank.AnimationInfoBuffer.capacity()!=(mode?animation:0)) return 10;
            for(unsigned i=0;i<bank.MeshesAndAnimations.size();++i) if(bank.MeshesAndAnimations[i]) return 11;
            bank.Reserve(trial,counts);
            if(bank.MeshesAndAnimations.size()!=trial) return 12;
        }
    }
    unsigned runs=0;
    CArray<char> data;
    for(unsigned mode=0;mode<2;++mode) {
        TestBank bank; bank.ReadOnly=mode!=0;
        unsigned meshCount=0,physicsCount=0,animationCount=0;
        for(unsigned i=0;i<64;++i) {
            unsigned long index=i*2, type=(i*5)%13;
            bank.Add(type,index,data);
            CMeshDataBankEntry* entry=bank.MeshesAndAnimations[index];
            if(type==3) ++physicsCount;
            else if(type>=6 && type<=10) ++animationCount;
            else if(type>=1 && type<=5) ++meshCount;
            else if(entry) return 1;
            if(i && bank.MeshesAndAnimations[index-1]) return 2;
            if(mode) {
                if(bank.MeshInfoBuffer.size()!=meshCount || bank.AnimationInfoBuffer.size()!=animationCount
                    || bank.PhysicsMeshInfoBuffer.size()!=physicsCount || bank.DynamicInfoBuffer.size()) return 3;
                if(type==3 && entry!=&bank.PhysicsMeshInfoBuffer.back()) return 4;
                if(type>=6 && type<=10 && entry!=&bank.AnimationInfoBuffer.back()) return 5;
                if((type==1 || type==2 || type==4 || type==5) && entry!=&bank.MeshInfoBuffer.back()) return 6;
            } else {
                if(bank.DynamicInfoBuffer.size()!=index+1 || bank.DynamicInfoBuffer[index].Get()!=entry) return 7;
                bank.Add(77,index,data);
                if(bank.DynamicInfoBuffer[index].Get()!=entry || bank.MeshesAndAnimations[index]!=entry) return 8;
            }
            ++runs;
        }
        CArray<CBankFileDataTypeCount> grow;
        unsigned oldMesh=bank.MeshInfoBuffer.capacity();
        unsigned oldPhysics=bank.PhysicsMeshInfoBuffer.capacity();
        unsigned oldAnimation=bank.AnimationInfoBuffer.capacity();
        for (unsigned kind=1;kind<=3;++kind) {
            CBankFileDataTypeCount count;
            count.DataType=kind==1?1:(kind==2?3:6);
            count.Count=100+kind;
            grow.push_back(count);
        }
        bank.Reserve(139,grow);
        if (bank.MeshesAndAnimations.size()!=139) return 13;
        for (unsigned tail=127;tail<139;++tail) if(bank.MeshesAndAnimations[tail]) return 14;
        if (bank.MeshInfoBuffer.capacity()!=(mode?101:oldMesh)
                || bank.PhysicsMeshInfoBuffer.capacity()!=(mode?102:oldPhysics)
                || bank.AnimationInfoBuffer.capacity()!=(mode?103:oldAnimation)) return 15;
        unsigned mi=0,pi=0,ai=0;
        for(unsigned step=0;step<64;++step) {
            unsigned kind=(step*5)%13, index=step*2;
            if(mode) {
                if(kind==3) {if(bank.PhysicsMeshInfoBuffer[pi++].GetIndex()!=index) return 16;}
                else if(kind>=6 && kind<=10) {if(bank.AnimationInfoBuffer[ai++].GetIndex()!=index) return 17;}
                else if(kind>=1 && kind<=5) {if(bank.MeshInfoBuffer[mi++].GetIndex()!=index) return 18;}
            } else if(kind>=1 && kind<=10 &&
                    (bank.DynamicInfoBuffer[index].Get()!=bank.MeshesAndAnimations[index]
                    || bank.MeshesAndAnimations[index]->GetIndex()!=index)) return 19;
        }
        if (bank.MeshInfoBuffer.size()!=mi || bank.PhysicsMeshInfoBuffer.size()!=pi
                || bank.AnimationInfoBuffer.size()!=ai) return 20;
    }
    printf("PASS %u real additions and 130 bank sizing operations using the shared production object\n",runs);
    puts(FABLE_MESH_BANK_PASS_PATTERN);
    return 0;
}
