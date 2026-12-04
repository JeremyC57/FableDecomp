#define FABLE_RETAIL_STLP_PASS22_FLARE_ABI
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#define FABLE_RETAIL_SUBTITLED_MESSAGE_PASS29
#define FABLE_RETAIL_SUBTITLE_GETMESSAGES_PASS30
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_CTOR_DTOR
#define FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS
#include "fable_string.h"
#include "engine/CArray.h"
#include "engine/CVectorMap.h"
#include "engine/CSubtitledMessage.h"

typedef std::pair<float, CSubtitledMessage::CCameraTag> Value;

extern template Value* FABLE_FASTCALL std::__copy(const Value*, const Value*, Value*, const std::random_access_iterator_tag&, int*);
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned sequence;
static unsigned copies;
static unsigned destroyed;
static unsigned char tokens[64];
CCharString::CCharString() : PStringData(reinterpret_cast<CCharStringData*>(&tokens[(++sequence) % 64])) {}
CCharString::CCharString(const CCharString& other) : PStringData(other.PStringData) { ++copies; }
CCharString::~CCharString() { ++destroyed; }
const CCharString& CCharString::operator=(const CCharString& other) { PStringData=other.PStringData; return *this; }
CWideString::CWideString() : PStringData(reinterpret_cast<CWideStringData*>(&tokens[(++sequence) % 64])) {}
CWideString::CWideString(const CWideString& other) : PStringData(other.PStringData) {}
CWideString::~CWideString() {}
const CWideString& CWideString::operator=(const CWideString& other) { PStringData=other.PStringData; return *this; }
CSubtitledMessage::CSubtitledMessage() : PSpeechBank(0), SpeechIndex(0), Speech3D(false) {}
CSubtitledMessage::CSubtitledMessage(const CSubtitledMessage& other)
    : PSpeechBank(other.PSpeechBank), SpeechIndex(other.SpeechIndex), Speech3D(other.Speech3D),
      Text(other.Text), Narrator(other.Narrator) { ++copies; }
CSubtitledMessage::~CSubtitledMessage() { ++destroyed; }
static void initialise(Value& value, int i) { value.first = (float)(3*i+1); value.second.CameraFocusPosition = static_cast<NConversationTypes::EConversationCameraFocus>(i % 7); value.second.CameraPosition = static_cast<NConversationTypes::EConversationCameraPosition>(i % 12); }
static bool equal(const Value& a, const Value& b) { return a.first==b.first && memcmp(&a.second,&b.second,sizeof(a.second))==0; }

int main()
{
    const unsigned counts[] = {0,1,2,5,13};
    for (unsigned x=0; x<5; ++x) {
        unsigned count=counts[x];
        unsigned i;
        unsigned long storage[15*sizeof(Value)/sizeof(unsigned long) + 2];
        unsigned long output[15*sizeof(Value)/sizeof(unsigned long) + 2];
        memset(storage,0x77,sizeof(storage)); memset(output,0xdd,sizeof(output));
        Value* source=reinterpret_cast<Value*>(storage+1);
        Value* dest=reinterpret_cast<Value*>(output+1);
        for (i=0; i<count; ++i) {
            new (source+i) Value();
            initialise(source[i],i);
            new (dest+i) Value();
        }
        copies=destroyed=0;
        Value* (FABLE_FASTCALL *volatile invoke)(const Value*,const Value*,Value*,const std::random_access_iterator_tag&,int*)=&std::__copy<const Value*,Value*,int>;
        Value* result = invoke(static_cast<const Value*>(source),static_cast<const Value*>(source+count),dest,std::random_access_iterator_tag(),static_cast<int*>(0));
        if (result!=dest+count) return 2;
        for (i=0; i<count; ++i) if (!equal(source[i],dest[i])) return 3;
        for(i=0;i<count;++i) { source[i].~Value(); dest[i].~Value(); }
        if(storage[0]!=0x77777777 || output[0]!=0xdddddddd) return 5;
        if(storage[1+count*sizeof(Value)/4]!=0x77777777 || output[1+count*sizeof(Value)/4]!=0xdddddddd) return 6;
    }
    puts("00718530_TEST PASS 5");
    return 0;
}
