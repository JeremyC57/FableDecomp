#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <new>
class C3DSkeletalMorph {public:unsigned id;};
struct Counter {unsigned refs;void (__fastcall *dispose)(void*);void* arg;};
template<class T>class CCountedPointer {
public:
    T* object;Counter* count;
    CCountedPointer(T* value, Counter* info):object(value),count(info){}
    template<class U>CCountedPointer(const CCountedPointer<U>&);
    ~CCountedPointer();
};
static unsigned releases;static C3DSkeletalMorph token;
static void __fastcall dispose(void* arg){assert(arg==&token);++releases;}
int main(){
    for(unsigned i=0;i<8192;++i){
        C3DSkeletalMorph other={i};
        C3DSkeletalMorph* value=(i&1)?&other:0;
        Counter* info=(i&2)?new Counter:0;
        unsigned before=(i%13)+1;
        if(info){info->refs=before;info->dispose=dispose;info->arg=&token;}
        unsigned old=releases;
        unsigned storage[2];typedef CCountedPointer<const C3DSkeletalMorph> Handle;
        Handle* handle=new(storage) Handle(value,info);
        handle->~Handle();
        assert(!storage[0] && !storage[1]);
        bool final=info && before==1;assert(releases==old+unsigned(final));
        if(info && !final){assert(info->refs==before-1);delete info;}
    }
    puts("005ba0cc_TEST PASS 8192 typed skeletal pointers");
}
