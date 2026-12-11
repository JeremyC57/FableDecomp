#include <string.h>
#include <stdio.h>
class CSpawnedFuncBase { public: virtual void OnPredicateFail(); };
#ifndef FABLE_TEST_LINK_SUBJECT
void CSpawnedFuncBase::OnPredicateFail() {}
#endif
int main() {
    for(unsigned i=0;i<256;++i) {
        unsigned char record[52], expected[52];
        for(unsigned j=0;j<sizeof(record);++j) record[j]=(unsigned char)(i+j);
        memcpy(expected,record,sizeof(record));
        reinterpret_cast<CSpawnedFuncBase*>(record)->CSpawnedFuncBase::OnPredicateFail();
        if(memcmp(expected,record,sizeof(record))) return 1;
    }
    puts("00cdd410_TEST PASS, 256 unchanged states");
    return 0;
}
