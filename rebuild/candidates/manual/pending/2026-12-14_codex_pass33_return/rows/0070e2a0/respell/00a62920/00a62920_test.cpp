#define FABLE_TEST_LINK_SUBJECT
#include "engine/Win32Types.h"
#include <string.h>
typedef unsigned long DWORD;
typedef void* HANDLE;
typedef DWORD (__stdcall* ThreadProc)(void*);
extern "C" {
__declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION*);
__declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION*);
__declspec(dllimport) HANDLE __stdcall CreateEventA(void*,int,int,const char*);
__declspec(dllimport) int __stdcall SetEvent(HANDLE);
__declspec(dllimport) HANDLE __stdcall CreateThread(void*,unsigned long,ThreadProc,void*,unsigned long,DWORD*);
__declspec(dllimport) DWORD __stdcall WaitForSingleObject(HANDLE,DWORD);
__declspec(dllimport) int __stdcall CloseHandle(HANDLE);
}
const DWORD WAIT_OBJECT_0=0,INFINITE=0xffffffff;
#include <stdio.h>
#include <new>
#define FABLE_RETAIL_CCRITICALSECTIONLOCK
#include "engine/CCriticalSectionLock.h"
static CRITICAL_SECTION section;
static HANDLE entered,releaseWorker;
static DWORD __stdcall worker(void*) {
    EnterCriticalSection(&section);SetEvent(entered);
    WaitForSingleObject(releaseWorker,INFINITE);LeaveCriticalSection(&section);
    return 0;
}
int main(int argc,char**){
    InitializeCriticalSection(&section);
    union {long alignment;unsigned char bytes[12];} raw;
    for(unsigned i=0;i<8192;++i){
        memset(raw.bytes,0x71,sizeof(raw));new(raw.bytes) CCriticalSectionLock(section,(i%2)!=0);
        CRITICAL_SECTION* saved=0;memcpy(&saved,raw.bytes,sizeof(saved));
        if(saved!=&section||raw.bytes[4]!=1||raw.bytes[8]!=0x71)return 1;
        LeaveCriticalSection(&section);
    }
    if(argc==1){DeleteCriticalSection(&section);puts("00a62920_TEST PASS 8192 uncontended critical section acquisitions");return 0;}
    entered=CreateEventA(0,0,0,0);releaseWorker=CreateEventA(0,0,0,0);
    DWORD id=0;HANDLE thread=CreateThread(0,0,worker,0,0,&id);
    if(!thread||WaitForSingleObject(entered,10000)!=WAIT_OBJECT_0)return 1;
    unsigned missed=0;
    for(unsigned k=0;k<1024;++k){
        memset(raw.bytes,0x71,sizeof(raw));new(raw.bytes) CCriticalSectionLock(section,true);
        if(raw.bytes[4]==0)++missed;else LeaveCriticalSection(&section);
    }
    SetEvent(releaseWorker);if(WaitForSingleObject(thread,10000)!=WAIT_OBJECT_0)return 1;
    CloseHandle(thread);CloseHandle(entered);CloseHandle(releaseWorker);DeleteCriticalSection(&section);
    if(missed!=1024)return 1;
    puts("00a62920_TEST PASS 8192 lock acquisitions and 1024 contended try-locks");return 0;
}
