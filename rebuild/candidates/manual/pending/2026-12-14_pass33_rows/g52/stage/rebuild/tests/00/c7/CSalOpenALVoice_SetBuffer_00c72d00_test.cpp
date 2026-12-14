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

#ifndef FABLE_TEST_CODA_OWNERS
// The protected overload is a separate owner. Exercise its buffer-ID dispatch
// and error propagation here without including its translation unit.
inline int CSalOpenALVoice::SetBuffer(CSalBuffer& buffer)
{
    unsigned int id;
    int result = GetBufferID(buffer, id);
    if (result < 0) return result;
    CSalOpenAL& api = GetOpenAL();
    api.GetError();
    api.SourceI(m_uiVoice, 0x1009, id);
    return api.CheckError();
}
#endif
int main() {
    // Only the observed GetBufferID and Release slots at +4c and +8 are supplied.
    // All selected branches, the protected overload, CheckError, SourceI and the
    // ALGetProcAddress fixture execute inside this linked executable.
    VoiceCallbacks callbacks;
    unsigned int* table;
    memcpy(&table,&callbacks,sizeof(table));
    struct Case { unsigned int state,queue; bool buffer; int id,ae,expected; const char* events; };
    const Case cases[]={
        {0x1011,0,false,0,0,0,"sb"}, {0x1012,0,false,0,0,0,"stb"},
        {0x1013,4,false,0,0,0,"st"}, {0x1014,8,false,0,0,0,"s"},
        {0x1011,0,true,0,0,0,"siebe"}, {0x1013,4,true,-17,0,-17,"stir"},
        {0x1012,4,true,0,0xa005,-5,"stieber"}, {0x1014,0,true,0,0xa001,-9,"sieber"}
    };
    for (unsigned int i=0;i<sizeof(cases)/sizeof(cases[0]);++i) for (unsigned mode=0;mode<2;++mode) {
        const Case& c=cases[i]; double sourceStore[64],voiceStore[32];int bufferStorage;
        memset(sourceStore,0,sizeof(sourceStore));memset(voiceStore,0,sizeof(voiceStore));
        unsigned char* al=(unsigned char*)&g_OpenAL;
        // Alternate the cached API calls and the imported, router-backed lazy resolution path.
        bool cached=mode!=0;
        writeWord(al,0x68,cached?functionAddress(state):0);
        writeWord(al,0x7c,cached?functionAddress(stop):0);
        writeWord(al,0x5c,cached?functionAddress(bind):0);
        writeWord(al,0xe0,cached?functionAddress(error):0);
        writeWord(al,0xe8,functionAddress(resolve)); al[0x104]=1;
        currentState=c.state; idResult=c.id; alError=c.ae;errorReads=0;
        currentVoice=31+i; bufferID=71+i; expectedBuffer=c.buffer?(void*)&bufferStorage:0;
        writeWord(voiceStore,0,(unsigned int)table);writeWord(voiceStore,0x58,currentVoice);
        writeWord(voiceStore,0x5c,11);writeWord(voiceStore,0x60,12);writeWord(voiceStore,0x0c,13);
        writeWord(sourceStore,0x5c,c.queue);writeWord(sourceStore,0x78,(unsigned int)expectedBuffer);
        // Validate the resolver and protected overload before the virtual driver.
        if (g_OpenAL.ALGetProcAddress((unsigned char*)"alGetError")!=(void*)error) return 2;
        if (c.buffer) {
            used=0;trace[0]=0;
            int inner=reinterpret_cast<BufferAccess*>(voiceStore)->SetBuffer(*reinterpret_cast<CSalBuffer*>(&bufferStorage));
            if (inner!=c.expected || failed || strcmp(trace,c.id<0?"i":"iebe")) return 3;
            errorReads=0;
            writeWord(al,0x5c,cached?functionAddress(bind):0);
            writeWord(al,0xe0,cached?functionAddress(error):0);
        }
        used=0;trace[0]=0;
        CSalOpenALVoice* voice=reinterpret_cast<CSalOpenALVoice*>(voiceStore);
        int result=voice->CSalOpenALVoice::SetBuffer(reinterpret_cast<const CCodaSource*>(sourceStore));
        bool reset=c.queue && !c.buffer;
        if (result!=c.expected || strcmp(trace,c.events) || failed
            || readWord(voiceStore,0x5c)!=(reset?0:11) || readWord(voiceStore,0x60)!=(reset?0:12)
            || readWord(voiceStore,0xc)!=(reset?0:13)) {
            fprintf(stderr,"case %u returned %d, trace %s, expected %s\n",i,result,trace,c.events);
            return 1;
        }
    }
    puts("16 cases");
    puts("00c72d00_TEST PASS");
    return 0;
}


