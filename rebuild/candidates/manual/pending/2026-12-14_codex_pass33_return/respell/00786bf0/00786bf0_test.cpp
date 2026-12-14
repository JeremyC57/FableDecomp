#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
static unsigned disposed;
class C3DSkeletalMorph {
public:
    virtual ~C3DSkeletalMorph(){ ++disposed; }
};
struct Info {unsigned refs;void (__fastcall *destroy)(void*);void* value;};
template<class T>class CCountedPointer {
public:
    T* value;
    Info* info;
    void Reset(T*);
    void ReleaseData();
};
int main(){
    for(unsigned i=0;i<8192;++i) {
        CCountedPointer<C3DSkeletalMorph> handle={0,0};
        disposed=0;
        C3DSkeletalMorph* first=(i&1)?new C3DSkeletalMorph:0;
        handle.Reset(first);
        assert(handle.value==first && !disposed);
        if(first) assert(handle.info && handle.info->refs==1 && handle.info->value==first);
        else assert(!handle.info);
        CCountedPointer<C3DSkeletalMorph> second=handle;
        bool shared=first && i%3==0;
        if(shared) ++second.info->refs;
        C3DSkeletalMorph* next=(i&2)?new C3DSkeletalMorph:0;
        handle.Reset(next);
        assert(handle.value==next && disposed==unsigned(first && !shared));
        if(shared) {
            assert(second.info->refs==1 && second.info->value==first);
            second.ReleaseData();
        }
        if(next) assert(handle.info && handle.info->refs==1 && handle.info->value==next);
        else assert(!handle.info);
        handle.ReleaseData();
        assert(!handle.value && !handle.info && disposed==unsigned(first!=0)+unsigned(next!=0));
    }
    puts("00786bf0_TEST PASS 8192 skeletal handle adoption and release cases");
    return 0;
}
