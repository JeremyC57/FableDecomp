#include <stdio.h>
#include <string.h>

struct Slot { const char* text; };
struct List { Slot* begin; Slot* finish; Slot* limit; };
static const char* destroyed[8];
static unsigned destructors,assignments;
static Slot* assign(Slot* dest,const Slot* src) { ++assignments;dest->text=src->text;return dest; }
static void destroy(Slot* first,Slot* last) {
    while(first!=last) { destroyed[destructors++]=first->text; first->text="destroyed"; ++first; }
}
#ifdef _MSC_VER
extern "C" Slot* __fastcall run_erase(List*,void*,Slot*,Slot*);
#pragma comment(linker,"/alternatename:@run_erase@16=?erase@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEPAVCCharString@@PAV3@0@Z")
#pragma comment(linker,"/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@fixture_assign@12")
extern "C" Slot* __fastcall fixture_assign(Slot* dest,void*,const Slot* src) { return assign(dest,src); }
class CCharString;
namespace std {
template<class I> void __fastcall _Destroy(I,I);
template<> void __fastcall _Destroy<CCharString*>(CCharString* first,CCharString* last) {
    destroy(reinterpret_cast<Slot*>(first),reinterpret_cast<Slot*>(last));
}
}
#else
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
const CCharString& CCharString::operator=(const CCharString& x) {
    assign(reinterpret_cast<Slot*>(this),reinterpret_cast<const Slot*>(&x));return *this;
}
namespace std {
template<> void FABLE_FASTCALL _Destroy<CCharString*>(CCharString* first,CCharString* last) {
    destroy(reinterpret_cast<Slot*>(first),reinterpret_cast<Slot*>(last));
}
}
static Slot* run_erase(List* list,void*,Slot* first,Slot* last) {
    std::vector<CCharString>* data=reinterpret_cast<std::vector<CCharString>*>(list);
    return reinterpret_cast<Slot*>(data->erase(reinterpret_cast<CCharString*>(first),reinterpret_cast<CCharString*>(last)));
}
#endif
int main() {
    const char* initial[]={"guard-left","A","B","C","D","E","guard-right"};
    unsigned cases=0;
    for(int n=0;n<=5;++n) for(int i=0;i<=n;++i) for(int j=i;j<=n;++j) {
        Slot slots[7]; for(int x=0;x<7;++x) slots[x].text=initial[x];
        List data={slots+1,slots+1+n,slots+6};destructors=assignments=0;
        if (run_erase(&data,0,slots+1+i,slots+1+j)!=slots+1+i || data.begin!=slots+1 ||
            data.finish!=slots+1+n-(j-i) || data.limit!=slots+6 ||
            destructors!=(unsigned)(j-i) || assignments!=(unsigned)(n-j)) return 1;
        for(int x=0;x<n-(j-i);++x) if (slots[x+1].text!=initial[x+1+(x<i?0:j-i)]) return 2;
        for(int x=0;x<j-i;++x) if(destroyed[x]!=initial[1+n-(j-i)+x]) return 3;
        if(slots[0].text!=initial[0] || slots[6].text!=initial[6]) return 4;
        ++cases;
    }
    printf("0043336a_TEST PASS (%u range and lifetime cases)\n",cases);
    return 0;
}
