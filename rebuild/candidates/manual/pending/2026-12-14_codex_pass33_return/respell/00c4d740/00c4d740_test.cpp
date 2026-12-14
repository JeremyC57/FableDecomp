#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CSALBASEVOICE_NO_ISCREATED
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_SLOT_OVERRIDES
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_SOURCE_PLAY_PAUSE
#define FABLE_RETAIL_CSALOPENAL_SOURCE_INLINES
#define FABLE_RETAIL_CSALOPENAL_SOURCE_STOP
#define FABLE_RETAIL_CSALOPENAL_SOURCESTOP_INLINE
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALOPENALVOICE_SETBUFFER
#include "engine/CCodaSource.h"
#include "engine/CSalOpenALVoice.h"



#pragma comment(lib, "kernel32.lib")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern "C" __declspec(dllimport) void* __stdcall GetModuleHandleA(const char*);
static int routed, direct, boot, token;
static void* __cdecl downstream(unsigned char* text) {
    ++routed;
    return strcmp((const char*)text,"alGetError")==0 ? &token : 0;
}
extern "C" __declspec(dllexport) void* __cdecl alGetProcAddress(unsigned char* text) {
    if (!strcmp((const char*)text,"alGetProcAddress")) {
        ++boot;
        return reinterpret_cast<void*>(downstream);
    }
    ++direct;
    return strcmp((const char*)text,"alGetError")==0 ? &token : 0;
}
int main() {
    for (unsigned k=0;k<4;++k) {
        unsigned words[128]={0};
        CSalOpenAL* device=reinterpret_cast<CSalOpenAL*>(words);
        words[1]=(unsigned)GetModuleHandleA(0);
        if(!words[1] || !::GetProcAddress((HMODULE)words[1],"alGetProcAddress")) return 1;
        const bool cached=(k&1)!=0,router=(k&2)!=0;
        words[0xe8/4]=cached?(unsigned)downstream:0;
        words[0x104/4]=router;
        direct=routed=boot=0;
        for(int i=0;i<1024;++i) {
            unsigned char* name=(unsigned char*)(i&1 ? "alGetError":"missing");
            if(device->ALGetProcAddress(name)!=(i&1 ? &token:0)) return 2;
            if(boot!=int(router && !cached) || direct!=(!router && !cached ? i+1:0) ||
               routed!=(router || cached ? i+1:0)) return 3;
        }
    }
    puts("4096 cached, direct and routed lookups\n00c4d740_TEST PASS");
    return 0;
}
