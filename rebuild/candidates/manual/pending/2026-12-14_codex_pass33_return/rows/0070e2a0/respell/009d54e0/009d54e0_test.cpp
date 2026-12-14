#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
struct _RTL_CRITICAL_SECTION {unsigned long opaque[6];};
class CCriticalSectionLock {
public:CCriticalSectionLock(_RTL_CRITICAL_SECTION&,bool);~CCriticalSectionLock();
private:_RTL_CRITICAL_SECTION& section;bool locked;
};
class CBankFileAsyncData {public:bool IsFinished()const;};
static void* want;static unsigned enters,leaves,depth,errors;
inline CCriticalSectionLock::CCriticalSectionLock(_RTL_CRITICAL_SECTION& s,bool tryOnly):section(s),locked(true){
    if(&s!=want||tryOnly||depth)++errors;++depth;++enters;
}
inline CCriticalSectionLock::~CCriticalSectionLock(){if(&section!=want||!locked||depth!=1)++errors;--depth;++leaves;}
int main(){
    unsigned long bank[128],raw[18],before[18];unsigned char* bytes=reinterpret_cast<unsigned char*>(raw);
    want=reinterpret_cast<unsigned char*>(bank)+0x14c;
    {CCriticalSectionLock seed(*reinterpret_cast<_RTL_CRITICAL_SECTION*>(want),false);}
    for(unsigned i=0;i<8192;++i){
        for(unsigned j=0;j<sizeof(raw);++j)bytes[j]=static_cast<unsigned char>(i+j);
        raw[10]=reinterpret_cast<unsigned long>(bank);
        bytes[0x44]=static_cast<unsigned char>(i%2);bytes[0x46]=static_cast<unsigned char>((i/2)%2);
        memcpy(before,raw,sizeof(raw));if(i%2)reinterpret_cast<unsigned char*>(before)[0x46]=0;
        if(reinterpret_cast<const CBankFileAsyncData*>(raw)->IsFinished()!=bool(i%2))return 1;
        if(memcmp(before,raw,sizeof(raw))||depth||enters!=i+2||leaves!=i+2||errors)return 1;
    }puts("009d54e0_TEST PASS 8192 synchronized asynchronous completion queries");return 0;
}
