#define FABLE_TEST_LINK_SUBJECT
#define FABLE_TEST_TRESPASSER_DECLARATIONS
#include "007badd0.cpp"
#include <assert.h>
#include <stdio.h>
#include <limits.h>
struct CTrespasserTest {
    static EOpinionDeedType read(const CTCTrespasser& value,long index) { return value.GetDeedType(index); }
};
int main() {
    unsigned char buffer[sizeof(CTCTrespasser)];
    const CTCTrespasser& subject=*reinterpret_cast<const CTCTrespasser*>(buffer);
    for(long i=-32768;i<=32767;++i)
        assert(CTrespasserTest::read(subject,i)==(i==0?10:i==1?11:i==2?2:0));
    assert(CTrespasserTest::read(subject,LONG_MIN)==0 && CTrespasserTest::read(subject,LONG_MAX)==0);
    puts("65538 signed trespass deed index cases");puts("007badd0_TEST PASS");
}
