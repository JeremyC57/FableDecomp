#define FABLE_TEST_LINK_SUBJECT
#include <cstdio>
#include <cstring>
#include <cstdlib>
class CParentDefClassBase{public:CParentDefClassBase& operator=(const CParentDefClassBase&);};
class CDefClassBase;
class CCardDef{public:virtual void Copy(const CDefClassBase*);};
struct CardStorage {unsigned long words[17];};
static void* target;static const void* input;static unsigned calls;
inline CParentDefClassBase& CParentDefClassBase::operator=(const CParentDefClassBase& other){
    if(this!=target || &other!=input)std::abort();
    if(this!=&other)std::memcpy(reinterpret_cast<char*>(this)+4,reinterpret_cast<const char*>(&other)+4,0x35);
    ++calls;return *this;
}
int main(){
    CardStorage to,from;target=&to;input=&from;
    CParentDefClassBase& base=*reinterpret_cast<CParentDefClassBase*>(&to);
    base=*reinterpret_cast<CParentDefClassBase*>(&from);
    for(unsigned i=0;i<16384;++i){
        for(unsigned k=0;k<17;++k){to.words[k]=i*37+k*119;from.words[k]=0x71390000+i+k*32767;}
        const CardStorage previous=to;target=&to;input=i&1?&to:&from;const CardStorage& desired=i&1?previous:from;calls=0;
        reinterpret_cast<CCardDef*>(&to)->CCardDef::Copy(reinterpret_cast<const CDefClassBase*>(input));
        if(calls!=1 || to.words[0]!=previous.words[0] || std::memcmp(reinterpret_cast<char*>(&to)+4,reinterpret_cast<const char*>(&desired)+4,0x35) ||
          std::memcmp(reinterpret_cast<char*>(&to)+0x39,reinterpret_cast<const char*>(&previous)+0x39,3) || to.words[15]!=desired.words[15] || to.words[16]!=desired.words[16])return 2;
    }
    std::puts("004ec0f0_TEST PASS 16384 distinct and self card assignments");return 0;
}
