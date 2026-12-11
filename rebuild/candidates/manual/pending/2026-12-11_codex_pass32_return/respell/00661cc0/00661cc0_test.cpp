#include <stdio.h>
#include <string.h>
#ifdef FABLE_TEST_LINK_SUBJECT
class CThingCreatureBase { public: static float __fastcall GetPersonalSpaceRadius(); };
#else
#include "00661cc0.cpp"
#endif
int main() {
    for(int i=0;i<1024;++i) {
        const float result=CThingCreatureBase::GetPersonalSpaceRadius();
        unsigned bits;memcpy(&bits,&result,sizeof(bits));if(bits!=0x3f4ccccd)return 1;
    }
    puts("00661cc0_TEST PASS");return 0;
}
