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

CSalOpenAL g_OpenAL;
CSalOpenAL::~CSalOpenAL() {}
CSalHw::~CSalHw() {}
#ifndef FABLE_TEST_CODA_OWNERS
inline CCodaObjectBase::~CCodaObjectBase() {}
extern "C" inline void __cdecl CodaFree(void* p) { free(p); }
#else
static void __stdcall releaseMemory(void* p) { free(p); }
void (__stdcall* CODA_MemFree)(void*)=releaseMemory;
#endif

static char trace[32];
static unsigned int used, currentState, currentVoice, bufferID;
static int idResult, alError, errorReads;
static void* expectedBuffer;
static int failed;
static void record(char letter) { trace[used++]=letter; trace[used]=0; }
static void state(unsigned int voice,int property,int* value) {
    if (voice!=currentVoice || property!=0x1010) failed=1;
    record('s'); *value=currentState;
}
static void stop(unsigned int voice) {
    if (voice!=currentVoice) failed=1;
    record('t');
}
static void bind(unsigned int voice,int property,int value) {
    if (voice!=currentVoice || property!=0x1009 || value!=(expectedBuffer?(int)bufferID:0)) failed=1;
    record('b');
}
static int error() { record('e'); return errorReads++==0?0:alError; }
static void* resolve(unsigned char* name) {
    if (!strcmp((const char*)name,"alGetSourcei")) return (void*)state;
    if (!strcmp((const char*)name,"alSourceStop")) return (void*)stop;
    if (!strcmp((const char*)name,"alSourcei")) return (void*)bind;
    if (!strcmp((const char*)name,"alGetError")) return (void*)error;
    failed=1; return 0;
}
class VoiceCallbacks {
public:
    virtual ~VoiceCallbacks() {}
    virtual void createSlot() {}

    virtual void release() { record('r'); }
    virtual void unusedSlot03() {}
    virtual void unusedSlot04() {}
    virtual void unusedSlot05() {}
    virtual void unusedSlot06() {}
    virtual void unusedSlot07() {}
    virtual void unusedSlot08() {}
    virtual void unusedSlot09() {}
    virtual void unusedSlot10() {}
    virtual void unusedSlot11() {}
    virtual void unusedSlot12() {}
    virtual void unusedSlot13() {}
    virtual void unusedSlot14() {}
    virtual void unusedSlot15() {}
    virtual void unusedSlot16() {}
    virtual void unusedSlot17() {}
    virtual void unusedSlot18() {}
    virtual int buffer(CSalBuffer& ref,unsigned int& id) {
        if (&ref!=expectedBuffer) failed=1;
        record('i');id=bufferID;return idResult;
    }
};
static void writeWord(void* base,unsigned int offset,unsigned int word) {
    memcpy((char*)base+offset,&word,sizeof(word));
}
static unsigned int readWord(void* base,unsigned int offset) {
    unsigned int word; memcpy(&word,(char*)base+offset,sizeof(word)); return word;
}
template<class T> static unsigned int functionAddress(T function) {
    typedef char OneWordFunctionPointer[(sizeof(function)==4)?1:-1];
    unsigned int word; memcpy(&word,&function,4); return word;
}

#ifndef FABLE_TEST_CODA_OWNERS
inline void* CSalOpenAL::ALGetProcAddress(unsigned char* name)
{
    if (!m_pGetProcAddress) {
        m_pGetProcAddress=(void* (__cdecl*)(unsigned char*))::GetProcAddress(m_hModule,"alGetProcAddress");
        if (m_bRouter)
            m_pGetProcAddress=(void* (__cdecl*)(unsigned char*))m_pGetProcAddress((unsigned char*)"alGetProcAddress");
    }
    return m_pGetProcAddress(name);
}
#endif

struct BufferAccess : CSalOpenALVoice {
    using CSalOpenALVoice::SetBuffer;
};
int main() {
    VoiceCallbacks callbacks;
    unsigned int* table;
    memcpy(&table,&callbacks,sizeof(table));
    for(unsigned trial=0;trial<4096;++trial) {
        unsigned int voiceStore[64]={0}, bufferStorage[16]={0};
        unsigned char* al=(unsigned char*)&g_OpenAL;
        writeWord(al,0x5c,trial&1?functionAddress(bind):0);
        writeWord(al,0xe0,trial&2?functionAddress(error):0);
        writeWord(al,0xe8,functionAddress(resolve)); al[0x104]=1;
        currentVoice=401+trial; bufferID=trial*97+3; expectedBuffer=bufferStorage;
        writeWord(voiceStore,0,(unsigned int)table);writeWord(voiceStore,0x58,currentVoice);
        idResult=trial&4?-17:trial&8?3:0;
        alError=trial&16?0xa005:trial&32?0xa001:0;
        used=0; trace[0]=0; errorReads=0;
        if (g_OpenAL.ALGetProcAddress((unsigned char*)"alGetError")!=(void*)error) return 2;
        int value=reinterpret_cast<BufferAccess*>(voiceStore)->SetBuffer(*reinterpret_cast<CSalBuffer*>(bufferStorage));
        int expected=idResult<0?idResult:alError==0xa005?-5:alError?-9:0;
        if (value!=expected || failed || strcmp(trace,idResult<0?"i":"iebe")) {
            printf("case %u got %d trace %s\n",trial,value,trace); return 1;
        }
    }
    puts("4096 protected buffer calls\n00c72a40_TEST PASS");
    return 0;
}
