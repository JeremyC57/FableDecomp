#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_OPINION_TRAITS_CTOR
#include "engine/COpinionPersonalityDef.h"
#include <new>
#include <stdio.h>
#include <stdlib.h>

template<class T> T* ConstructArray(void*,unsigned);

#ifndef FABLE_TEST_WITH_TRAITS
static unsigned calls;
static COpinionPersonalityTraits* next;
inline COpinionPersonalityTraits::COpinionPersonalityTraits()
{
    if (this!=next) abort();
    ++next;
    BaseOffset=static_cast<float>(++calls);
}
#endif

int main()
{
    float space[9*68+2];
    for (unsigned i=0;i<8192;++i) {
        unsigned n=i%69;
        for (unsigned j=0;j<9*68+2;++j) space[j]=-7;
        COpinionPersonalityTraits* begin=reinterpret_cast<COpinionPersonalityTraits*>(space+1);
#ifndef FABLE_TEST_WITH_TRAITS
        typedef COpinionPersonalityTraits Traits;
        float single[9];
        next=reinterpret_cast<Traits*>(single);
        new (single) Traits;
        calls=0;
        next=begin;
#endif
        if (ConstructArray<COpinionPersonalityTraits>(space+1,n)!=begin) return 1;
#ifndef FABLE_TEST_WITH_TRAITS
        if (calls!=n || next!=begin+n) return 2;
#endif
        for (unsigned k=0;k<n;++k) {
#ifdef FABLE_TEST_WITH_TRAITS
            if (begin[k].BaseOffset!=0 || begin[k].HeroStatScaling!=1 ||
                begin[k].VillageOpinionScaling!=1 || begin[k].TimeScalingRunIn!=1 ||
                begin[k].TimeScalingRunOut!=1 || begin[k].PeakScalingIfPos!=1 ||
                begin[k].PeakScalingIfNeg!=1 || begin[k].PersistScalingIfPos!=1 ||
                begin[k].PersistScalingIfNeg!=1) return 3;
#else
            if (begin[k].BaseOffset!=k+1) return 4;
#endif
        }
        if (space[0]!=-7 || space[n*9+1]!=-7) return 5;
    }
    puts("004038c0_TEST PASS 8192 guarded arrays, counts 0 through 68");
    return 0;
}
