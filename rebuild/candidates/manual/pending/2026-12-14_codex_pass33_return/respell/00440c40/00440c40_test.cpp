#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <new>

static unsigned live;
static unsigned releases;
static unsigned expected;
class CEnginePrimitiveHandle {
public:
    CEnginePrimitiveHandle() : index(live++) {}
    virtual ~CEnginePrimitiveHandle() {
        assert(index==expected++);
        --live;
        ++releases;
    }
    unsigned index;
};
namespace std {
template<class T>class allocator {};
template<class T,class A=allocator<T> >class vector {
public:
    T* first;
    T* last;
    T* limit;
    ~vector();
};
}
typedef std::vector<CEnginePrimitiveHandle> Handles;
int main() {
    assert(sizeof(CEnginePrimitiveHandle)==8 && sizeof(Handles)==12);
    for(unsigned i=0;i<8192;++i) {
        unsigned count=i%18;
        unsigned capacity=count+(i/18)%3;
        unsigned storage[5]={11,0,0,0,22};
        Handles* v=new(storage+1) Handles;
        if(capacity) {
            v->first=(CEnginePrimitiveHandle*)malloc(capacity*sizeof(CEnginePrimitiveHandle));
            assert(v->first);
            v->last=v->first+count;
            v->limit=v->first+capacity;
            for(unsigned j=0;j<count;++j) new(v->first+j) CEnginePrimitiveHandle;
        } else v->first=v->last=v->limit=0;
        assert(live==count);
        expected=releases=0;
        v->~Handles();
        assert(!live && releases==count && storage[0]==11 && storage[4]==22);
    }
    puts("00440c40_TEST PASS 8192");
}
