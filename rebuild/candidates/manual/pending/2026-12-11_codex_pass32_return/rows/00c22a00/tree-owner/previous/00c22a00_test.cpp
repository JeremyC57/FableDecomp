#include <stdio.h>
#include <stdlib.h>
#include <new>
#ifdef FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_PK_FRALLOC_TEARDOWN_PASS32
#include "core/libpk/PKCFrallocStatic.h"
#else
#include "00c22a00.cpp"
#endif
typedef CUnprovenFrallocElement_00C22920 Element;
typedef PKCFrallocStatic<Element> Pool;
template<> void Pool::Return(Element*) {}
template<> Element* Pool::Take() { return 0; }
static void* expected[2];
static unsigned int freed;
static bool observing, wrong;
static Pool* subject;
static void* originalVptr;
void __cdecl operator delete[](void* p) throw()
{
    if (observing) {
        if (freed>=2 || p != expected[freed] || *reinterpret_cast<void**>(subject)!=originalVptr) wrong=true;
        ++freed;
    }
    free(p);
}
static bool exercise(bool hasStore, bool hasList)
{
    union { double alignment; unsigned char bytes[sizeof(Pool)]; } storage;
    subject=new (&storage) Pool;
    originalVptr=*reinterpret_cast<void**>(subject);
    subject->m_pData=hasStore ? static_cast<Element*>(malloc(sizeof(Element)*3)) : 0;
    subject->FreeList=hasList ? static_cast<Element**>(malloc(sizeof(Element*)*3)) : 0;
    expected[0]=subject->FreeList;
    expected[1]=subject->m_pData;
    freed=0; wrong=false; observing=true;
    subject->~Pool();
    observing=false;
    return freed==2 && !wrong;
}
int main()
{
    for (unsigned int flags=0; flags<4; ++flags) if (!exercise((flags&1)!=0,(flags&2)!=0)) return 1;
    puts("00c22a00_TEST PASS");
    return 0;
}
