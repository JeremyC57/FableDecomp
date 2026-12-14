#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_WAD_ADD_FILE_PASS24
#include "engine/CWADBankStateBlock.h"

#include <stdio.h>
#ifndef FABLE_TEST_WITH_WAD
inline void CWADBankStateBlock::GetDefault(CBankStateBlock&) {}
inline unsigned long CWADBankStateBlock::CreateCRC() { return 0; }
#endif
inline CBankStateBlock::~CBankStateBlock() {}
inline CWADBankStateBlock::~CWADBankStateBlock() {}
class TestState : public CWADBankStateBlock {
public:
    void SetFrom(const CBankStateBlock& other) { Set(&other); }
};
int main() {
    TestState source, destination;
    for(unsigned value=0;value<256;++value) {
        unsigned char* a=reinterpret_cast<unsigned char*>(&source)+4;
        unsigned char* b=reinterpret_cast<unsigned char*>(&destination)+4;
        *a=static_cast<unsigned char>(value);
        *b=static_cast<unsigned char>(255-value);
        source.GetDefault(destination);
        destination.SetFrom(source);
        if(source.CreateCRC()!=0 || destination.CreateCRC()!=0 || *a!=value || *b!=255-value) return 1;
    }
    puts("00a3a2e0_TEST PASS 256 cases");
    return 0;
}
