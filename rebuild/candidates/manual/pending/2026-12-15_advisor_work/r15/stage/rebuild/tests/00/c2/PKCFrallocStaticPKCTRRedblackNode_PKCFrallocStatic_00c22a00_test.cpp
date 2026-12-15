// Test for 0x00C22A00 PKCFrallocStatic<PKCTRRedblackNode>::~PKCFrallocStatic: includes the row's unit, so it exercises the landed text.
#include <stdio.h>
#include <stdlib.h>
#include <new>
#include "../src/compiled/00/c2/PKCFrallocStaticPKCTRRedblackNode_PKCFrallocStatic_00c22a00.cpp"
// Fixtures: the vftable's two slots, and operator delete[] recording the order (retail: the ring at +0x14 first, then the nodes at +0x10).
template<class T> void PKCFrallocStatic<T>::Return(T*) { }
template<class T> T* PKCFrallocStatic<T>::Take() { return 0; }
static void* freed[4];
static int nfreed;
void __cdecl operator delete[](void* p) { if (nfreed < 4) freed[nfreed] = p; ++nfreed; }
struct Probe { void* vptr; };
int main()
{
    void* storage = malloc(sizeof(PKCFrallocStatic<PKCTRRedblackNode>));
    PKCFrallocStatic<PKCTRRedblackNode>* pool = (PKCFrallocStatic<PKCTRRedblackNode>*)storage;
    ((Probe*)storage)->vptr = 0;
    pool->m_pData = (PKCTRRedblackNode*)0xAAAA0;
    pool->FreeList = (PKCTRRedblackNode**)0xBBBB0;
    pool->~PKCFrallocStatic();
    int ok = nfreed == 2 && freed[0] == (void*)0xBBBB0 && freed[1] == (void*)0xAAAA0 && ((Probe*)storage)->vptr != 0;
    free(storage);
    puts(ok ? "00c22a00_TEST PASS" : "00c22a00_TEST FAIL");
    return ok ? 0 : 1;
}
