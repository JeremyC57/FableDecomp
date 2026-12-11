#define FABLE_RETAIL_STLP_FILL_CHAR
#define FABLE_RETAIL_CCHARSTRING_APPEND_TEXT
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCHARSTRING_FORMAT_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_SPRINTF
#define FABLE_RETAIL_CCHARSTRING_APPEND_CHAR
#define FABLE_RETAIL_CCHARSTRINGDATA_FRIEND
#define FABLE_RETAIL_SHOVE_STRING_CLEANUP_PASS23
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#ifdef FABLE_TEST_LINK_SUBJECT
#include "fable_string.h"
#include "stlport/fable_containers.h"
CCharString FABLE_FASTCALL GFIntVectorToCharString(const std::vector<long>&);
#else
#include "0099fb60.cpp"
#endif
#include <stdio.h>
#include <string.h>

#include "string-fixture.h"
#ifdef TEST_ASSIGNMENT_OWNER
extern "C" const CCharString* AssignListResult(CCharString*,const CCharString*);
#endif
int main()
{
    unsigned state=721305;
    for (unsigned sample=0;sample<4096;++sample) {
        unsigned count=sample%33;
        long values[34];
        char expected[512]={0};
        for (unsigned i=0;i<count;++i) {
            state=state*1664525+1013904223;
            values[i]=static_cast<long>(state);
            if ((i+sample)%17==0) values[i]=(-2147483647L-1);
            if ((i+sample)%11==0) values[i]=2147483647L;
            if ((i+sample)%7==0) values[i]=0;
            if (i) strcat(expected,i+1==count ? " and " : ", ");
            sprintf(expected+strlen(expected),"%ld",values[i]);
        }
        values[count]=127493;
        {
            std::vector<long> input(count,0L);
            for(unsigned i=0;i<count;++i) input[i]=values[i];
            CCharString text=GFIntVectorToCharString(input);
            CCharString shared(text);
#ifdef TEST_ASSIGNMENT_OWNER
            {
                CCharString assigned;
                if (AssignListResult(&assigned,&text)!=&assigned ||
                    assigned.GetAsCharArray()!=text.GetAsCharArray() ||
                    AssignListResult(&assigned,&assigned)!=&assigned) return 4;
            }
#endif
            for(unsigned i=0;i<count;++i) if(input[i]!=values[i]) return 3;
            if (text.GetAsCharArray()!=shared.GetAsCharArray() || strcmp(text.GetAsCharArray(),expected) || strcmp(shared.GetAsCharArray(),expected)
                || values[count]!=127493 || StringObserver::live()!=2) return 1;
        }
        if (StringObserver::live()!=0) return 2;
    }
    printf("4096 integer lists, sizes 0..32, count and copy lifetime balanced\n0099fb60_TEST PASS\n");
    return 0;
}
