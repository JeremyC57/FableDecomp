#define FABLE_RETAIL_DEF_CLASS_BASE_CTOR_DECL
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOR_NODEFAULT
// CDegradableDef::Transfer -- persist degradation stages and sort parsed stages by decreasing health
// Leaf: ?Transfer@CDegradableDef@@UAEXAAVCPersistContext@@@Z
// Flags: none
// Retail: 0067e290,273 bytes,virtual thiscall.
#define FABLE_RETAIL_CDEGRADABLEDEF_ORIGINAL_FUNCTORS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTCONTEXT_ISPARSINGTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFER_BINARY_BODY
#define FABLE_RETAIL_CPERSISTTRAITS_BOOL_CLASS
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_FOR_EACH_BODY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CDegradableDef.h"
#include "engine/CPersistContext.h"


#include "engine/CDefString.h"
#include <stdio.h>
#include <stdlib.h>
// Instrument the serialization boundary. The selected Transfer method is linked from production.
class TransferProbe : public CPersistContext {
public:
    void Set(EMode mode,CMemoryDataInputStream& in,CDataOutputStream& out) { Mode=mode;PLoadStream=&in;PSaveStream=&out; }
    void EnterText() { Mode=MODE_LOAD_TEXT; }
};
class WriteProbe : public CDataOutputStream {
public:
    void Write(const void*,long) { abort(); }
    void SetPosition(unsigned long) { abort(); }
    unsigned long GetPosition() const { abort(); }
    void Close() { abort(); }
};
static TransferProbe* context;
static bool postParse;
static int records[10],numRecords;
static long loadedKind;
static bool firstFlag,secondFlag;
static unsigned checkCount,reads;
static void record(int code) { if(numRecords==10)abort();records[numRecords++]=code; }
void CPersistContext::CheckCRC(const char* key) { if(*key)abort();++checkCount; }
void CDataOutputStream::WriteSLONG(long n) { record(100+n); }
void CDataOutputStream::WriteEBOOL(bool n) { record(n?12:11); }
void CPersistTraits<bool>::TransferBinaryIn(CMemoryDataInputStream&,bool& n) { n=reads++?secondFlag:firstFlag;record(1); }
template<> void CPersistTraits<EEngineGraphicType>::TransferBinaryIn(CMemoryDataInputStream&,EEngineGraphicType& n) { n=static_cast<EEngineGraphicType>(loadedKind);record(2); }
template<> void FABLE_FASTCALL GFSerialiseVectorBinaryIn(CMemoryDataInputStream&,std::vector<CDegradableInfo>&) { record(3);if(postParse)context->EnterText(); }
template<> void FABLE_FASTCALL GFSerialiseVectorBinaryOut(CDataOutputStream&,std::vector<CDegradableInfo>&) { record(4);if(postParse)context->EnterText(); }
template<> void FABLE_FASTCALL std::sort(CDegradableInfo* first,CDegradableInfo* end,CDegradableDef::CIsHealth1GTHealth2 compare)
{
    for (CDegradableInfo* p=first;p!=end;++p) for (CDegradableInfo* q=p+1;q<end;++q)
        if(compare(*q,*p)) { CDegradableInfo copy=*p;*p=*q;*q=copy; }
}
bool CDegradableDef::CIsHealth1GTHealth2::operator()(const CDegradableInfo& a,const CDegradableInfo& b) const {return a.HealthPercentage>b.HealthPercentage;}
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
// This fixture has no def names or string payload. Every boundary string stays empty.
CCharString::CCharString() : PStringData(0) {}
CCharString::~CCharString() { if(PStringData)abort(); }
CDataInputStream::CDataInputStream() {}
CResource::CResource() {}
CDefClassBase::CDefClassBase() {}
CSubDefClassBase::CSubDefClassBase() {}
CDegradableDef::CDegradableDef() {}
CDegradableDef::~CDegradableDef() {}
CDegradableInfo::CDegradableInfo() : HealthPercentage(0),SmashParticleEmitter(0),BlocksNavigation(false) {}
CDataStream::~CDataStream() {}
CDataOutputStream::~CDataOutputStream() {}
void CDataInputStream::Close() { abort(); }
void CDataInputStream::SetPosition(unsigned long) { abort(); }
void CDataInputStream::ReadCompressed(void*,long) { abort(); }
void CDataInputStream::ReadZlibCompressed(void*,long) { abort(); }
CCharString CDataInputStream::ReadNullTerminatedString() { abort(); }
CWideString CDataInputStream::ReadNullTerminatedWString() { abort(); }
void CDataInputStream::InternalReadNextSourceChunk(const unsigned char*&,long&) { abort(); }
bool CDataInputStream::NeedsBufferedRead(long) { abort(); }
void CDataInputStream::InternalReadUnbuffered(unsigned char*,long) { abort(); }
void CMemoryDataInputStream::ReadCompressed(void*,long) { abort(); }
CCharString CMemoryDataInputStream::ReadNullTerminatedString() { abort(); }
CWideString CMemoryDataInputStream::ReadNullTerminatedWString() { abort(); }
void CIVCountedPointeeBase::Delete() const { abort(); }
CResource::~CResource() {}
bool CResource::UnloadResource() { abort(); }
unsigned long CResource::GetUnloadableMemory() const { abort(); }
bool CResource::IsResourceLoaded() const { abort(); }
void CResource::OnResourceLoaded() { abort(); }
bool CResource::CanAbortResourceLoad(long) const { abort(); }
void CResource::OnResourceLoadAborted() { abort(); }
unsigned long CResource::GetDebugMemoryInUse() const { abort(); }
void CResource::ResetDebugMemoryInUse() { abort(); }
bool CDefClassBase::UnloadResource() { abort(); }
CDefString CDefClassBase::GetInstantiationName() const { abort(); }
void CDefClassBase::SetInstantiationName(CDefString) { abort(); }
void CDefClassBase::AddSubDef(const CCharString&, long, long) { abort(); }
void CDefClassBase::RemoveSubDef(const CCharString&) { abort(); }
CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&) { abort(); }
const CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&) const { abort(); }
bool CDefClassBase::IsParentDef() const { abort(); }
void CDefClassBase::PostTransfer() { abort(); }
void CDefClassBase::InternalSaveBinary(CDataOutputStream&) { abort(); }
void CDefClassBase::InternalLoadBinary(CDataInputStream&) { abort(); }
void CDefClassBase::Validate(const CValidateDefinitionInitBase&, const CCharString&) const { abort(); }
CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> >* CDefClassBase::GetPSubDefInfoMap() { abort(); }
void CDegradableDef::Copy(const CDefClassBase*) { abort(); }
unsigned long CDegradableDef::GetSizeofClass() { abort(); }

int main(){
    CMemoryDataInputStream in;WriteProbe out;TransferProbe probe;context=&probe;
    unsigned cases=0;
    for(int load=0;load<2;++load) for(int post=0;post<2;++post) for(int flag=0;flag<4;++flag) for(int kind=1;kind<=3;++kind) {
        CDegradableDef def;def.Degradable=false;def.InitiallyBlocksNavigation=true;def.GraphicType=static_cast<EEngineGraphicType>(kind);
        for(int n=0;n<3;++n){CDegradableInfo info;info.HealthPercentage=float((n+1)%3);info.EngineGraphic.Type=9;info.SmashParticleEmitter=42+int(info.HealthPercentage);def.Degradations.push_back(info);}
        loadedKind=kind;firstFlag=(flag&1)!=0;secondFlag=(flag&2)!=0;postParse=post!=0;numRecords=0;checkCount=reads=0;
        probe.Set(load?CPersistContext::MODE_LOAD_BINARY:CPersistContext::MODE_SAVE_BINARY,in,out);
        def.CDegradableDef::Transfer(probe);
        if(checkCount!=4||numRecords!=4)return 1;
        if(load){if(records[0]!=1||records[1]!=2||records[2]!=1||records[3]!=3||def.Degradable!=firstFlag||def.InitiallyBlocksNavigation!=secondFlag)return 2;}
        else if(records[0]!=11||records[1]!=100+kind||records[2]!=12||records[3]!=4)return 3;
        for(int n=0;n<3;++n){const CDegradableInfo& i=def.Degradations[n];int v=post?2-n:(n+1)%3;
            if(i.HealthPercentage!=float(v)||i.SmashParticleEmitter!=42+v||i.EngineGraphic.Type!=(post?kind:9))return 4;}
        ++cases;
    }
    printf("0067e290_TEST PASS %u transfers\n",cases);return 0;
}
