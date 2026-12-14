#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
class CThing { public: unsigned id; };
class CBaseObject;
class CBaseIntelligentPointer { public: void* vf; CBaseObject* item; CBaseObject* GetPItem() const; };
class CThingFilter_IsNotList { public: const void* raw;const void* smart;bool operator()(const CThing&) const;};
template<class T>struct Range{T* first;T* last;T* limit;};
static unsigned reads;
inline CBaseObject* CBaseIntelligentPointer::GetPItem()const{++reads;return item;}
int main(){
    CThing objects[12];const CThing* raw[12];CBaseIntelligentPointer smart[12];unsigned errors=0,cases=0;
    smart[0].item=0;if(smart[0].GetPItem()!=0)++errors;
    for(unsigned n=0;n<=12;++n)for(unsigned shift=0;shift<12;++shift)for(unsigned needle=0;needle<12;++needle)for(unsigned mode=0;mode<3;++mode){
        int first=-1;for(unsigned i=0;i<n;++i){
            unsigned j=(i*3+shift)%13;const CThing* value=j<12?objects+j:0;
            raw[i]=value;smart[i].item=(CBaseObject*)value;
            if(first==-1 && j==needle)first=i;
        }
        Range<const CThing*> r={raw,raw+n,raw+12};Range<CBaseIntelligentPointer> s={smart,smart+n,smart+12};
        CThingFilter_IsNotList filter;filter.raw=mode==0?0:&r;filter.smart=mode==1?0:&s;
        reads=0;bool excluded=filter(objects[needle]);unsigned expectedReads=mode!=0?0:first==-1?n:unsigned(first+1);
        if(excluded!=(first==-1) || reads!=expectedReads)++errors;
        ++cases;
    }
    printf("006a7eb0_TEST %s cases=%u errors=%u\n",errors?"FAIL":"PASS",cases,errors);return errors!=0;
}
