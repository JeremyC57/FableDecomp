#define FABLE_RETAIL_CMOVABLERESOURCE
#include <stdio.h>
#define FABLE_RETAIL_CBANKFILEASYNCDATA_FREEBUFFER
// 009fdba0 CGraphicInfoFrame::UploadToVolumeTexture
// Flags: default
// Leaf: ?UploadToVolumeTexture@CGraphicInfoFrame@@ABE_NAAVCManagedTexture@@AAVCBankFileAsyncData@@K@Z
#define FABLE_RETAIL_CGRAPHICINFOFRAME_FREE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CRESOURCE_RESOURCELIST
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_BYTECOLOURDEPTH_OUTOFLINE
#define FABLE_RETAIL_CFRAMEDATA_UPLOADFRAME
#define FABLE_RETAIL_CMANAGEDTEXTURE_GETVOLUMETEXTURE
#define FABLE_RETAIL_CVOLUMETEXTURE_GETASTEXTURELIST
#define FABLE_RETAIL_CGRAPHICINFOFRAME_TOUCHFRAME
#define FABLE_RETAIL_CGRAPHICINFOFRAME_GETBANK_DIRECT
#define FABLE_RETAIL_CGRAPHICINFOFRAME_GETFRAME
#include "engine/CGraphicInfo.h"

bool CGraphicInfoFrame::UploadToVolumeTexture(CManagedTexture& managed_texture, CBankFileAsyncData& file_data, unsigned long mipmap_level) const
{
    return GetBank()->LoadVolumeGraphic(managed_texture, file_data, GraphicInfo->Header, true, mipmap_level, GraphicInfo->IsBump());
}

#include "engine/CBankFileAsyncData.h"
#include "engine/CDateAndTime.h"
bool CMovableResource::CanRelocateData(long) const { return false; }
unsigned long CMovableResource::Verify() const { return 0; }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CResourceBank::CResourceBank() { }
CResourceBank::~CResourceBank() { }
CResourceList::~CResourceList() { }
CBankFile::~CBankFile() {  }
bool CBankFile::OpenReadOnly(const CCharString&,unsigned long) { return false; }
void CBankFile::OpenReadWrite(const CCharString&,unsigned long,unsigned long) {  }
bool CBankFile::OpenFileReadOnly(const CWideString&,unsigned long) { return false; }
void CBankFile::OpenFileReadWrite(const CWideString&,unsigned long,unsigned long) {  }
void CBankFile::Close() {  }
void CBankFile::AddEntryMultipleFiles(const CCharString&,unsigned long,const CArray<CCharString>&,const CCountedPointer<CBankStateBlock>) {  }
void CBankFile::Update() {  }
unsigned long CBankFile::AdjustUpdateEntries() { return 0; }
void CBankFile::NotifyBankSize(unsigned long,const CArray<CBankFileDataTypeCount>&) {  }
void CBankFile::NotifyBankOpened() {  }
void CBankFile::NotifyEntryAdded(unsigned long,unsigned long,const CArray<char>&) {  }
void CBankFile::NotifyEntryUpdated(unsigned long,unsigned long,const CArray<char>&) {  }
void CBankFile::NotifyEntryRemoved(unsigned long) {  }
void CBankFile::NotifyPostEntriesLoaded() {  }
void CBankFile::PrepareDataForInclusion(unsigned long,const CArray<CCharString>&,unsigned long,const CCountedPointer<CBankStateBlock>,CDataOutputStream&,CDataOutputStream&) {  }
bool CBankFile::IsDiskFile(unsigned long,unsigned long) { return false; }
CDateAndTime CBankFile::GetLastModifiedTime(const CCharString&) { return CDateAndTime(); }
CCharString CBankFile::GetEnumerationType(unsigned long) const { return CCharString(); }
CBankFileAsync::~CBankFileAsync() {  }
void CBankFileAsync::OpenReadWrite(const CCharString&,unsigned long,unsigned long) {  }
bool CBankFileAsync::OpenFileReadOnly(const CWideString&,unsigned long) { return false; }
void CBankFileAsync::OpenFileReadWrite(const CWideString&,unsigned long,unsigned long) {  }
void CBankFileAsync::Close() {  }
CGraphicDataBank::~CGraphicDataBank() {  }
unsigned long CGraphicDataBank::GetNoFramesInGraphic(unsigned long) const { return 0; }
unsigned long CGraphicDataBank::GetGraphicFrameWidth(unsigned long,unsigned long) const { return 0; }
unsigned long CGraphicDataBank::GetGraphicFrameHeight(unsigned long,unsigned long) const { return 0; }
unsigned long CGraphicDataBank::GetGraphicMaxWidth(unsigned long) const { return 0; }
unsigned long CGraphicDataBank::GetGraphicMaxHeight(unsigned long) const { return 0; }
bool CGraphicDataBank::IsUsingSurfaces() const { return false; }
void CGraphicDataBank::Close() {  }
unsigned long CGraphicDataBank::GetDataFormatVersion() { return 0; }
void CGraphicDataBank::NotifyBankSize(unsigned long,const CArray<CBankFileDataTypeCount>&) {  }
void CGraphicDataBank::NotifyBankOpened() {  }
void CGraphicDataBank::NotifyEntryUpdated(unsigned long,unsigned long,const CArray<char>&) {  }
void CGraphicDataBank::NotifyEntryAdded(unsigned long,unsigned long,const CArray<char>&) {  }
void CGraphicDataBank::NotifyEntryRemoved(unsigned long) {  }
void CGraphicDataBank::PrepareDataForInclusion(unsigned long,const CArray<CCharString>&,unsigned long,const CCountedPointer<CBankStateBlock>,CDataOutputStream&,CDataOutputStream&) {  }
CBaseClass::CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CCharString::CCharString() {}
CCharString::~CCharString() {}
CBankFileAsyncData::CBankFileAsyncData(void* buffer,unsigned long n,CBankFileAsync& bank)
    : Data(buffer),Buffer(buffer),Length(n),BankFile(bank) {}
CBankFileAsyncData::~CBankFileAsyncData() {}
bool CBankFileAsyncData::OnFileReadBegin(void**,EThreadedFilePriority) { return true; }
void CBankFileAsyncData::OnFileReadCompletion(bool) {}
void CBankFileAsyncData::RelocateData(long,void*,void*,long) {}
bool CBankFileAsyncData::CanRelocateData(long) const { return false; }
bool CThreadedFileCallback::OnFileReadBegin(void**,EThreadedFilePriority) { return false; }
void CThreadedFileCallback::OnFileReadCompletion(bool) {}
static CGraphicDataBank* bank;
static CManagedTexture* texture;
static CBankFileAsyncData* entry;
static const CGraphicDataBank::CGraphicHeader* header;
static unsigned long entryType, level;
static bool returned, ok=true;
static int calls, lookups;
unsigned long CBankFile::GetEntryDataType(unsigned long index) const {
    ++lookups;
    ok &= index==27 && this==bank;
    return entryType;
}
bool CGraphicDataBank::LoadVolumeGraphic(CManagedTexture& tex,CBankFileAsyncData& file,
       const CGraphicHeader& h,bool first,unsigned long mip,bool bump) {
    ++calls;
    ok &= this==bank && &tex==texture && &file==entry && &h==header && first && mip==level && bump==(entryType==2);
    return returned;
}
bool CGraphicInfoFrame::IsFlatSequence() const {
    CGraphicInfo info;
    info.Bank=bank;
    info.Index=27;
    header=&info.Header;
    CGraphicInfoFrame* frame=const_cast<CGraphicInfoFrame*>(this);
    frame->GraphicInfo=&info;
    bool value=UploadToVolumeTexture(*texture,*entry,level);
    frame->GraphicInfo=0;
    return value;
}
bool CBankFileAsync::OpenReadOnly(const CCharString&,unsigned long) {
    CBankFileAsyncData data(0,0,*this);
    CManagedTexture tex;
    CGraphicInfoFrame frame;
    texture=&tex; entry=&data;
    return frame.IsFlatSequence();
}
int main() {
    CGraphicDataBank graphics;
    bank=&graphics;
    for(unsigned int k=0;k<10;++k) {
        entryType=k%5; level=(k&1)?0:17; returned=k>=5;
        bool value=graphics.CBankFileAsync::OpenReadOnly(CCharString(),0);
        ok &= value==returned;
    }
    if(!ok || calls!=10 || lookups!=10) return 1;
    puts("009fdba0_TEST PASS");
    return 0;
}
bool CResourceList::HandleFailedAllocation(unsigned long) { return false; }
CResource::CResource() { }
CResource::~CResource() { }
CFailedAllocationHandler::~CFailedAllocationHandler() { }
bool CResource::UnloadResource() { return false; }
unsigned long CResource::GetUnloadableMemory() const { return 0; }
bool CResource::IsResourceLoaded() const { return false; }
void CResource::OnResourceLoaded() {  }
bool CResource::CanAbortResourceLoad(long) const { return false; }
void CResource::OnResourceLoadAborted() {  }
unsigned long CResource::GetDebugMemoryInUse() const { return 0; }
void CResource::ResetDebugMemoryInUse() {}
void CIVCountedPointeeBase::Delete() const {}