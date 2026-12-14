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
        unsigned sourceWords[2],destWords[2];typedef CCountedPointer<C3DSkeletalMorph> Source;
        typedef CCountedPointer<const C3DSkeletalMorph> Target;
        Source* source=new(sourceWords) Source(value,info);
        Target* target=new(destWords) Target(*source);
        assert(target->object==value && target->count==info);
        assert(source->object==value && source->count==info && releases==old);
        if(info){assert(info->refs==before+1);delete info;}
    }
    puts("005ba124_TEST PASS 8192 typed skeletal pointers");
}
