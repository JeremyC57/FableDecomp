// Deletes a list through its class table, so that the row 0x00C23990 runs from slot 4: the destructor runs once, then the memory is freed; with flag bit 0 clear it is not freed.
#include <stdio.h>
#include <new>
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

struct CStreamBuffer;
static int g_destroyed = 0;
static void* g_freed = 0;
void __cdecl operator delete(void* block) { g_freed = block; }

// The other functions of the class table; none of them runs here.
template <class T> PKCTRList<T>::~PKCTRList() { ++g_destroyed; }
template <class T> void PKCTRList<T>::MorphToArray() { }
template <class T> void PKCTRList<T>::MorphToTree() { }
template <class T> T* PKCTRList<T>::Find(const T*) { return 0; }
template <class T> void PKCTRList<T>::Remove(T*) { }
template <class T> void PKCTRList<T>::Add(T*) { }
template <class T> void PKCTRList<T>::ForEach(void*) { }
template <class T> T* PKCTRList<T>::GetFirst() { return 0; }
template <class T> T* PKCTRList<T>::GetLast() { return 0; }
template <class T> T* PKCTRList<T>::GetItemByIndex(long) { return 0; }
template <class T> void PKCTRList<T>::Reserve(long) { }
template <class T> long PKCTRList<T>::GetCount() { return 0; }

// Without a class table of its own (novtable) a list keeps the table that PKCTRList<T>'s constructor stores, the one in the row's object.
struct __declspec(novtable) CTestList : PKCTRList<CStreamBuffer> {
    CTestList() : PKCTRList<CStreamBuffer>(0) { }
    virtual int IsEqual(const void*, const void*) const { return 0; }
    virtual int IsLess(const void*, const void*) const { return 0; }
    virtual int IsKeyEqual(const void*, const void*) const { return 0; }
    virtual int IsKeyLess(const void*, const void*) const { return 0; }
};

int main()
{
    PKCTRList<CStreamBuffer>* list = ::new CTestList;
    list->~PKCTRList();                          // slot 4 with the flag clear
    bool ok = g_destroyed == 1 && g_freed == 0;
    ::new (list) CTestList;
    delete list;                                 // slot 4 with the flag set
    ok = ok && g_destroyed == 2 && g_freed == list;
    printf(ok ? "CLandscapeBackgroundPatch_00c23990_TEST PASS\n" : "FAIL\n");
    return ok ? 0 : 1;
}
