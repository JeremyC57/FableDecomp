#include <stdio.h>
class CCharString { public: int Key; };
#ifndef FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_STLP_SORT_INLINE
#define FABLE_RETAIL_STLP_SORT2_CHARSTRING_PASS32
#else
#define FABLE_RETAIL_STLP_SORT2_FASTCALL
#endif
#include "stlport/fable_containers.h"

static CCharString *First,*Last;
static int Intro,Insert,Tail,ExpectedDepth,Failed;
namespace std {
template<class Iter,class T,class Size,class Compare>
void __fastcall __introsort_loop(Iter first,Iter last,T* type,Size depth,Compare) {
    ++Intro;
    if(first!=First||last!=Last||type||depth!=ExpectedDepth) ++Failed;
}
template<class Iter,class Compare>
void __fastcall __insertion_sort(Iter first,Iter last,Compare) {
    ++Insert;
    if(first!=First||last!=(Last-First>16?First+16:Last))++Failed;
    for(Iter p=first;p<last;++p) {
        int value=p->Key;Iter k=p;
        while(k!=first && (k-1)->Key>value){k->Key=(k-1)->Key;--k;}
        k->Key=value;
    }
}
template<class Iter,class Compare>
void __fastcall __unguarded_insertion_sort(Iter first,Iter last,Compare) {
    ++Tail;
    if(first!=First+16||last!=Last)++Failed;
    for(Iter p=first;p<last;++p) {
        int value=p->Key;Iter k=p;
        while(k!=First && (k-1)->Key>value){k->Key=(k-1)->Key;--k;}
        k->Key=value;
    }
}
template void __fastcall __introsort_loop(CCharString*,CCharString*,CCharString*,int,less<CCharString>);
template void __fastcall __insertion_sort(CCharString*,CCharString*,less<CCharString>);
template void __fastcall __unguarded_insertion_sort(CCharString*,CCharString*,less<CCharString>);
}
int main() {
    CCharString a[98];
    for(int count=0;count<=96;++count)for(int repetition=0;repetition<16;++repetition) {
        First=a+1;Last=First+count;a[0].Key=909;a[count+1].Key=919;
        unsigned seed=(count+1)*(repetition+3);int histogram[33]={0};
        for(int i=0;i<count;++i){seed=seed*1664525+1013904223;First[i].Key=(seed>>16)%33;++histogram[First[i].Key];}
        Intro=Insert=Tail=Failed=ExpectedDepth=0;
        for(int n=count;n>1;n>>=1)ExpectedDepth+=2;
        std::sort(First,Last);
        if(Failed||Intro!=int(count!=0)||Insert!=int(count!=0)||Tail!=int(count>16)||a[0].Key!=909||a[count+1].Key!=919)return 1;
        for(int i=0;i<count;++i) {
            if(i && First[i].Key<First[i-1].Key)return 2;
            if(First[i].Key<0||First[i].Key>32||--histogram[First[i].Key]<0)return 3;
        }
    }
    puts("005e3a50_TEST PASS");return 0;
}
