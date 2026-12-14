#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <new>
#include <stdlib.h>

class CCardinalSpline {};
struct Info {
    unsigned count;
    void (__fastcall* drop)(void*);
    void* value;
};
static unsigned dropped,freed,destroyed,live,passed,bases;
static void* outer;
static Info* block;
static CCardinalSpline value;
static void __fastcall drop(void* p){
    assert(p==&value && !live && !freed && !dropped);
    ++dropped;
}
void operator delete(void* p){
    if(p==outer){
        assert(!destroyed && bases==1);
        ++destroyed;
    } else {
        assert(p==block && dropped==1 && !freed);
        ++freed;
        free(p);
    }
}
template<class T>class CCountedPointer {
public:
    T* data;
    Info* info;
    ~CCountedPointer();
};
typedef CCountedPointer<CCardinalSpline> Spline;
static void init(Spline* p,unsigned n){
    block=0;
    if(n){
        block=(Info*)malloc(sizeof(Info));
        assert(block);
        block->count=n;
        block->drop=drop;
        block->value=&value;
        p->data=&value;
        p->info=block;
    }
}
static void verify(unsigned n){
    assert(freed==unsigned(n==1) && dropped==freed);
    if(n>1){
        assert(block->count==n-1);
        free(block);
    }
}
int main(){
    for(unsigned i=0;i<16384;++i){
        unsigned storage[4]={99,0,0,55};
        Spline* p=new(storage+1) Spline;
        dropped=freed=0;
        init(p,i%8);
        p->~Spline();
        verify(i%8);
        assert(storage[0]==99 && !storage[1] && !storage[2] && storage[3]==55);
    }
    puts("0075f2b0_TEST PASS 16384");
    return 0;
}
