#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_LIBPK_AMBIENT_LISTS_PASS33
#include "libpk/PKCTRRedblackTree.h"

class CUnprovenListItem_012b4190 { public: unsigned long Key; };

typedef CUnprovenListItem_012b4190 Item;


template<class T> inline void PKCTRList<T>::MorphToArray() { abort(); }
template<class T> inline void PKCTRList<T>::MorphToTree() { abort(); }
template<class T> inline T* PKCTRList<T>::Find(const T*) { abort(); return 0; }
template<class T> inline void PKCTRList<T>::Remove(T*) { abort(); }
template<class T> inline void PKCTRList<T>::Add(T*) { abort(); }
template<class T> inline void PKCTRList<T>::ForEach(void*) { abort(); }
template<class T> inline T* PKCTRList<T>::GetFirst() { abort(); return 0; }
template<class T> inline T* PKCTRList<T>::GetLast() { abort(); return 0; }
template<class T> inline T* PKCTRList<T>::GetItemByIndex(long) { abort(); return 0; }
template<class T> inline void PKCTRList<T>::Reserve(long) { abort(); }
template<class T> inline long PKCTRList<T>::GetCount() { abort(); return 0; }
inline int CVtable_012b7ca0::IsEqual(const void*, const void*) const { abort(); return 0; }
inline int CVtable_012b7ca0::IsLess(const void*, const void*) const { abort(); return 0; }
inline int CVtable_012b7ca0::IsKeyEqual(const void*, const void*) const { abort(); return 0; }
inline int CVtable_012b7ca0::IsKeyLess(const void*, const void*) const { abort(); return 0; }
inline void CVtable_012b7ca0::TransferAllFrom(PKCTRList<CUnprovenListItem_012b7bc8>*) { abort(); }
inline int CVtable_012b7ce8::IsEqual(const void*, const void*) const { abort(); return 0; }
inline int CVtable_012b7ce8::IsLess(const void*, const void*) const { abort(); return 0; }
inline int CVtable_012b7ce8::IsKeyLess(const void*, const void*) const { abort(); return 0; }
inline void CVtable_012b7ce8::TransferAllFrom(PKCTRList<CUnprovenListItem_012b4190>*) { abort(); }
inline CUnprovenListItem_012b7bc8* CVtable_012b7ca0::FindByKey(const void*) { abort(); return 0; }
inline PKCContainer_00c17b70::~PKCContainer_00c17b70() {}
inline int PKCTRRedblackTree::IsArray() { abort(); return 0; }
inline int PKCTRRedblackTree::IsTree() { abort(); return 0; }
inline void PKCTRRedblackTree::MorphToArray(void*) { abort(); }
inline void PKCTRRedblackTree::MorphToTree(void*) { abort(); }
inline void PKCTRRedblackTree::Reserve(long) { abort(); }
inline void PKCTRRedblackTree::Add(void*,void*) { abort(); }
inline void PKCTRRedblackTree::Remove(void*,void*) { abort(); }
inline void* PKCTRRedblackTree::Find(void*,const void*) { abort(); return 0; }
inline void* PKCTRRedblackTree::FindByKey(void*,const void*) { abort(); return 0; }
inline void* PKCTRRedblackTree::GetItemByIndex(long) { abort(); return 0; }
inline long PKCTRRedblackTree::GetCount() { abort(); return 0; }
inline void* PKCTRRedblackTree::GetFirst() { abort(); return 0; }
inline void* PKCTRRedblackTree::GetLast() { abort(); return 0; }
inline void PKCTRRedblackTree::ForEach(void*) { abort(); }
inline int PKCContainer_00c17b70::IsArray() { abort(); return 0; }
inline int PKCContainer_00c17b70::IsTree() { abort(); return 0; }
inline void PKCContainer_00c17b70::MorphToArray(void*) { abort(); }
inline void PKCContainer_00c17b70::MorphToTree(void*) { abort(); }
inline void PKCContainer_00c17b70::Reserve(long) { abort(); }
inline void PKCContainer_00c17b70::Add(void*,void*) { abort(); }
inline void PKCContainer_00c17b70::Remove(void*,void*) { abort(); }
inline void* PKCContainer_00c17b70::Find(void*,const void*) { abort(); return 0; }
inline void* PKCContainer_00c17b70::FindByKey(void*,const void*) { abort(); return 0; }
inline void* PKCContainer_00c17b70::GetItemByIndex(long) { abort(); return 0; }
inline long PKCContainer_00c17b70::GetCount() { abort(); return 0; }
inline void* PKCContainer_00c17b70::GetFirst() { abort(); return 0; }
inline void* PKCContainer_00c17b70::GetLast() { abort(); return 0; }
inline void PKCContainer_00c17b70::ForEach(void*) { abort(); }

inline PKCTRRedblackTree::PKCTRRedblackTree(PKCTRAllocator*) {}
inline PKCTRRedblackTree::~PKCTRRedblackTree() {}

#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"

#include <string.h>
static char empty[1], message[256];
static unsigned hooks, breaks, releases;
char* _afxPchNil=empty;
PFNASSERTHOOK g_pfnAssertHook=0;
inline CString& __fastcall CString::operator<<(const char* text) {
    if (m_pchData==empty) { m_pchData=message; message[0]=0; }
    assert(strlen(m_pchData)+strlen(text)<sizeof(message));
    strcat(m_pchData,text);
    return *this;
}
inline CString& __fastcall CString::operator<<(long v) {
    char line[20];
    sprintf(line,"%ld",v);
    return *this << line;
}
inline CString::~CString() { if (m_pchData==message) ++releases; }
inline CDebugBreak::CDebugBreak() { ++breaks; }
static void __fastcall hook(const char* text) {
    assert(text==message && releases+1==breaks);
    ++hooks;
}
int main() {
    CVtable_012b7ce8 list(0);
    CString witness;
    witness << 0L;
    CDebugBreak linkBreak;
    for(unsigned i=0;i<4096;++i) {
        g_pfnAssertHook=(i&1)?hook:0;
        assert(list.IsKeyEqual(0,0)==0);
        assert(strstr(message,"PKCTRList.h(39) : Error: Cannot resolve access to a key object in a list!\n"));
        assert(releases==i+1 && breaks==i+2 && hooks==(i+1)/2);
    }
    puts("00c454e0_TEST PASS 4096 diagnostic paths");
    return 0;
}
