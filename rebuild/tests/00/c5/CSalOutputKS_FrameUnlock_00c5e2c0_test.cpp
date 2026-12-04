#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMUTEX_ENTER_LEAVE
#define FABLE_RETAIL_CSALOUTPUTKS_WRITE_DATA
#include "engine/CSalOutputKS.h"
extern "C" {
__declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION*);
__declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION*);
__declspec(dllimport) DWORD __stdcall GetLastError();
__declspec(dllimport) void __stdcall SetLastError(DWORD);
}
CCodaObjectBase::~CCodaObjectBase() {}
CSalOutput::~CSalOutput() {}
CSalOutputKS::CSalOutputKS() {}
CSalOutputKS::~CSalOutputKS() {}
bool CSalOutput::CreateReverbBuffer(unsigned int) { return false; }
CSalFile::~CSalFile() {}
CSalKsPin::~CSalKsPin() {}
CSalMutex::~CSalMutex() {}
CSalEvent::~CSalEvent() {}
CSalThread::~CSalThread() {}
bool CSalOutputKS::Create(const GUID*,HWND,bool) {return false;}
void CSalOutputKS::Release() {}
bool CSalOutputKS::CreateBuffer(unsigned int,unsigned int) {return false;}
void CSalOutputKS::ReleaseBuffer() {}
bool CSalOutputKS::FrameIsReady() {return false;}
void* CSalOutputKS::FrameLock() {return 0;}
unsigned int CSalOutputKS::GetMinBufferSamples() const {return 0;}
extern "C" void __cdecl CodaFree(void* x) { free(x); }
static KsPacketHeader* expected;
static HANDLE device;
static unsigned requests, invalidRequests;
extern "C" BOOL __stdcall ObserveFramePacket(HANDLE handle,DWORD code,void* input,DWORD inputSize,
                             void* output,DWORD size,DWORD* returned,OVERLAPPED* signal)
{
    if (handle!=device || code!=0x002f8013 || input || inputSize || !returned ||
        output!=&expected->header || size!=expected->header.Size || signal!=&expected->signal)
        ++invalidRequests;
    *returned=size;
    return ++requests%2==0;
}
static void setWord(unsigned char* record,unsigned offset,unsigned val) { memcpy(record+offset,&val,sizeof(val)); }
static unsigned word(const unsigned char* record,unsigned offset) { unsigned value; memcpy(&value,record+offset,sizeof(value)); return value; }
static void submit(CSalOutput& output,void* token)
{
    output.FrameUnlock(token);
}
int main()
{
    CSalOutputKS output;
    unsigned char* self=reinterpret_cast<unsigned char*>(&output);
    KsPacketHeader packets[3];
    memset(packets,0,sizeof(packets));
    for(unsigned i=0;i<3;++i) packets[i].header.Size=sizeof(KSSTREAM_HEADER)+i;
    device=(HANDLE)-1;
    memcpy(self+16,&device,sizeof(device));
    KsPacketHeader* table=packets; memcpy(self+20,&table,sizeof(table));
    setWord(self,32,3);setWord(self,36,7);setWord(self,40,0);
    CRITICAL_SECTION* lock=reinterpret_cast<CRITICAL_SECTION*>(self+0x44);
    InitializeCriticalSection(lock);
    unsigned int observedErrors=0;
    for(unsigned i=0;i<8;++i) {
        expected=&packets[i%3];
        SetLastError(0);
        submit(output,&packets[(i+1)%3]);
        if(GetLastError()==6) ++observedErrors;
        if(word(self,36)!=8+i || word(self,40)!=(i+1)%3) return 1;
    }
    DeleteCriticalSection(lock);
    if (invalidRequests || (requests!=8 && observedErrors!=8)) return 2;
    printf("00c5e2c0_TEST PASS eight unlocks, two wraps, %u checked packets, %u invalid-device responses\n",requests,observedErrors);
    return 0;
}