#define FABLE_RETAIL_CTCTALK_GETDIALOGUEVOICE_DECL_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCTalk.h"

#include <stdio.h>
#include <string.h>
static const CCharString* expected;
static int copies, releases, errors;
inline CCharString::CCharString(const CCharString& x):PStringData(x.PStringData)
{
    if(&x!=expected) ++errors;
    ++copies;
}
inline CCharString::~CCharString() { ++releases; }
struct Handle : CCharString {
    static CCharStringData* CCharString::* member() {return &Handle::PStringData;}
};
int main()
{
    union {double align;unsigned char raw[sizeof(CTCTalk)];} talk;
    union {double align;unsigned char bytes[64];} pool;
    memset(talk.raw,0,sizeof talk.raw);
    expected=reinterpret_cast<const CCharString*>(talk.raw+0x38);
    CTCTalk* obj=reinterpret_cast<CTCTalk*>(talk.raw);
    {CCharString check(*expected);}
    if(copies!=1 || releases!=1) return 4;
    copies=releases=0;
    for(int i=0;i<4096;++i) {
        CCharStringData* value=i&1?reinterpret_cast<CCharStringData*>(pool.bytes+(i&28)):0;
        memcpy(talk.raw+0x38,&value,4);
        {
            CCharString result=obj->GetDialogueVoice();
            if(result.*Handle::member()!=value || copies!=i+1) return 1;
        }
        if(releases!=copies || expected->*Handle::member()!=value) return 2;
    }
    if(errors) return 3;
    puts("004faee0_TEST PASS 4096 voice copies");
    return 0;
}
