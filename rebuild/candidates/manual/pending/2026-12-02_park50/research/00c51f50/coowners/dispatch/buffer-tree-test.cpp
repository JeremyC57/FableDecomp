#define TEST_LISTENER
#define TEST_SOURCE
#define TEST_DISPATCH
#define FABLE_RETAIL_CEAXBUFFER_CTOR_PASS23
#include "../properties/tests/PropertyFixture.inc"
#include "engine/CEAXBuffer.h"
extern "C" const GUID DSPROPSETID_EAX30_ListenerProperties = { 0xa8fa6882u, 0xb476, 0x11d3, {0xbd,0xb9,0,0xc0,0xf0,0x2d,0xdf,0x87} };
extern "C" const GUID DSPROPSETID_EAX30_BufferProperties = { 0xa8fa6881u, 0xb476, 0x11d3, {0xbd,0xb9,0,0xc0,0xf0,0x2d,0xdf,0x87} };
extern "C" const GUID EAXPROPERTYID_EAX40_FXSlot0={0xc4d79f1e,0xf1ac,0x436b,{0xa8,0x1d,0xa7,0x38,0xe7,0x4,0x54,0x69}};
extern "C" const GUID EAXPROPERTYID_EAX40_FXSlot1={0x8c00e96,0x74be,0x4491,{0x93,0xaa,0xe8,0xad,0x35,0xa4,0x91,0x17}};
extern "C" const GUID EAXPROPERTYID_EAX40_FXSlot2={0x1d433b88,0xf0f6,0x4637,{0x91,0x9f,0x60,0xe7,0xe0,0x6b,0x5e,0xdd}};
extern "C" const GUID EAXPROPERTYID_EAX40_FXSlot3={0xefff08ea,0xc7d8,0x44ab,{0x93,0xad,0x6d,0xbd,0x5f,0x91,0x0,0x64}};
extern "C" const GUID EAXPROPERTYID_EAX40_Context = { 0x1d4870adu, 0xdef, 0x43c0, {0xa4, 0xc, 0x52, 0x36, 0x32, 0x29, 0x63, 0x42} };
extern "C" const GUID EAXPROPERTYID_EAX40_Source = { 0x1b86b823u, 0x22df, 0x4eae, {0x8b, 0x3c, 0x12, 0x78, 0xce, 0x54, 0x42, 0x27} };
CEAXBuffer::CEAXBuffer(CEAXListener* listener, long, long, EAXVERSION, _CHANGES**)
    : m_lpEAXListener(listener) {}
static _CHANGES ClearedEvent,CommittedEvent,InitialEvent;
static int Clears,Commits,SetterCalls,SeenCase,SeenFlags,FixtureCases;
static long SetterResult,CommitResult;
static unsigned long SeenSlot,SeenSize;
static const void* SeenPointer;
static unsigned char SeenValue[32];
CEAXListener::~CEAXListener(){}
CEAXBuffer::~CEAXBuffer(){}
void CEAXListener::ClearEvents(){++Clears;lpChanges=&ClearedEvent;}
long CEAXListener::CommitDeferredSettings(){++Commits;lpChanges=&CommittedEvent;return CommitResult;}
int CEAXBuffer::CommitEAX3(){return m_lpEAXListener->CommitDeferredSettings();}
static void ResetTest(){Clears=Commits=SetterCalls=0;SeenCase=-1;SeenSlot=SeenSize=0xffffffffUL;SeenPointer=0;SeenFlags=-1;SetterResult=CommitResult=0;memset(SeenValue,0,sizeof(SeenValue));++FixtureCases;}
long CEAXBuffer::SetAllParameters(const EAXSOURCEPROPERTIES* value){++SetterCalls;SeenCase=1;SeenPointer=value;return SetterResult;}
long CEAXBuffer::SetObstructionParameters(const EAXOBSTRUCTIONPROPERTIES* value){++SetterCalls;SeenCase=2;SeenPointer=value;return SetterResult;}
long CEAXBuffer::SetOcclusionParameters(const EAXOCCLUSIONPROPERTIES* value){++SetterCalls;SeenCase=3;SeenPointer=value;return SetterResult;}
long CEAXBuffer::SetExclusionParameters(const EAXEXCLUSIONPROPERTIES* value){++SetterCalls;SeenCase=4;SeenPointer=value;return SetterResult;}
long CEAXBuffer::SetDirect(long value){++SetterCalls;SeenCase=5;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXBuffer::SetDirectHF(long value){++SetterCalls;SeenCase=6;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXBuffer::SetRoom(long value){++SetterCalls;SeenCase=7;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXBuffer::SetRoomHF(long value){++SetterCalls;SeenCase=8;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXBuffer::SetObstruction(long value){++SetterCalls;SeenCase=9;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXBuffer::SetObstructionLFRatio(float value){++SetterCalls;SeenCase=10;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXBuffer::SetOcclusion(long value){++SetterCalls;SeenCase=11;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXBuffer::SetOcclusionLFRatio(float value){++SetterCalls;SeenCase=12;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXBuffer::SetOcclusionRoomRatio(float value){++SetterCalls;SeenCase=13;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXBuffer::SetOcclusionDirectRatio(float value){++SetterCalls;SeenCase=14;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXBuffer::SetExclusion(long value){++SetterCalls;SeenCase=15;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXBuffer::SetExclusionLFRatio(float value){++SetterCalls;SeenCase=16;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXBuffer::SetOutsideVolumeHF(long value){++SetterCalls;SeenCase=17;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXBuffer::SetDopplerFactor(float value){++SetterCalls;SeenCase=18;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXBuffer::SetRolloffFactor(float value){++SetterCalls;SeenCase=19;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXBuffer::SetRoomRolloffFactor(float value){++SetterCalls;SeenCase=20;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXBuffer::SetAirAbsorptionFactor(float value){++SetterCalls;SeenCase=21;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXBuffer::SetFlags(unsigned long value){++SetterCalls;SeenCase=22;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXBuffer::SetSendParameters(const EAXSOURCESENDPROPERTIES* value,unsigned long size){++SetterCalls;SeenCase=23;SeenSize=size;SeenPointer=value;return SetterResult;}
long CEAXBuffer::SetAllSendParameters(const EAXSOURCEALLSENDPROPERTIES* value,unsigned long size){++SetterCalls;SeenCase=24;SeenSize=size;SeenPointer=value;return SetterResult;}
long CEAXBuffer::SetOcclusionSendParameters(const EAXSOURCEOCCLUSIONSENDPROPERTIES* value,unsigned long size){++SetterCalls;SeenCase=25;SeenSize=size;SeenPointer=value;return SetterResult;}
long CEAXBuffer::SetExclusionSendParameters(const EAXSOURCEEXCLUSIONSENDPROPERTIES* value,unsigned long size){++SetterCalls;SeenCase=26;SeenSize=size;SeenPointer=value;return SetterResult;}
long CEAXBuffer::SetActiveFXSlotID(const GUID* value,unsigned long size){++SetterCalls;SeenCase=27;SeenSize=size;SeenPointer=value;return SetterResult;}

int CCodaEAX::Create()
{
    m_pEnvFX = 0;
    memset(&m_EAX3State, 0, sizeof(m_EAX3State));
    CEAXListener fx;
    CEAXBuffer buffer(&fx, 0, 0, static_cast<EAXVERSION>(0), 0);
    EAXSOURCE_tag src = {};
    src.lpEAXBuffer = &buffer;
    _CHANGES listenerChange = {};
    CommittedEvent.id = EAX3BUFFER;
    CommittedEvent.property = 5;
    CommittedEvent.next = &listenerChange;
    listenerChange.id = EAX3LISTENER;
    listenerChange.property = 5;
    for (int level = -96; level <= 96; ++level) {
        for (int path = 0; path < 4; ++path) {
            ResetTest();
            long input = level + 1;
            src.eax4SourceProp.lDirect = input - 1;
            src.EAX30BP.lDirect = -1234;
            m_EAX3State.lRoom = -2345;
            CommittedEvent.Buffer.eax30BP.lDirect = level*3;
            listenerChange.eax30LP.lRoom = level*7;
            if (path == 1) SetterResult = -6;
            if (path == 2) CommitResult = -7;
            bool repeated = path == 3;
            if (repeated) src.eax4SourceProp.lDirect = input;
            int result = SetEAX4Buffer(EAXSOURCE_DIRECT, &src, &input, sizeof(input), 7);
            assert(result == (path == 1 ? -6 : path == 2 ? -7 : 0));
            assert(src.eax4SourceProp.lDirect == input);
            assert(Clears == !repeated && SetterCalls == !repeated);
            assert(Commits == (path == 0 || path == 2));
            assert(src.EAX30BP.lDirect == (path == 0 ? level*3 : -1234));
            assert(m_EAX3State.lRoom == (path == 0 ? level*7 : -2345));
            if (!repeated) {
                assert(SeenCase == EAXSOURCE_DIRECT);
                assert(!memcmp(SeenValue, &input, sizeof(input)));
            }
        }
    }
    printf("EAX_BUFFER_TREE PASS %u\n", FixtureCases);
    return 0;
}
int main()
{
    CCodaEAX context;
    return context.Create();
}
