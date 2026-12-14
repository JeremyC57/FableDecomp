#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingFilter_IsInQuestOrNullQuest.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

struct StringStorage {
    const char* data;
    unsigned length;
    unsigned capacity;
    long owners;
};

int main()
{
    static const char* texts[]={"", "NULL", "null", "Quest", "Quest", "QuEst", "Q", "QQ"};
    StringStorage storage[8];
    unsigned thing[32]={0};
    for(unsigned i=0;i<8;++i) {
        storage[i].data=texts[i];
        storage[i].length=strlen(texts[i]);
        storage[i].capacity=storage[i].length;
        storage[i].owners=2;
    }
    const CBasicString<char>& first=*reinterpret_cast<CBasicString<char>*>(&storage[0]);
    assert(first=="" && !(first=="Quest"));
    for(unsigned test=0;test<8192;++test) {
        unsigned a=test%9,b=(test/9)%9;
        StringStorage* left=a<8?storage+a:0;
        StringStorage* right=b<8?storage+b:0;
        thing[0x58/4]=reinterpret_cast<unsigned>(left);
        const CThing& actor=*reinterpret_cast<CThing*>(thing);
        const CThingFilter_IsInQuestOrNullQuest& match=*reinterpret_cast<CThingFilter_IsInQuestOrNullQuest*>(&right);
        bool same=left==right || (left&&right&&!strcmp(left->data,right->data));
        bool expected=same || !left || !left->length || !strcmp(left->data,"NULL");
        assert(match(actor)==expected);
    }
    puts("006a7c60_TEST PASS 8192 null, shared, equal, distinct and case-sensitive section names");
    return 0;
}
