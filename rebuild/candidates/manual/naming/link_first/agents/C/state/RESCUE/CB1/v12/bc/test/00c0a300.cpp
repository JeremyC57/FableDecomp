// Behaviour test for 0x00C0A300: asking an unkeyed list for a key gives 0 after the message with file and line 44 and one debugger break; the message goes to the hook when there is one. It runs the row's own code.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include "../src/compiled/00/c0/global_PKCTRListErrorHandler200c0a300_00c0a300.cpp"
#define FABLE_RETAIL_BANK_CLASS
#include "libpk/CStreamSoundBank.h"
#include "libpk/CSoundSystemOwner.h"
int PKCContainer_00c17b70::IsArray() { return 0; }  int PKCContainer_00c17b70::IsTree() { return 0; }  void PKCContainer_00c17b70::MorphToArray(void*) { }  void PKCContainer_00c17b70::MorphToTree(void*) { }  void PKCContainer_00c17b70::Reserve(long) { }
void PKCContainer_00c17b70::Add(void*, void*) { }  void PKCContainer_00c17b70::Remove(void*, void*) { }  void* PKCContainer_00c17b70::Find(void*, const void*) { return 0; }  void* PKCContainer_00c17b70::FindByKey(void*, const void*) { return 0; }
void* PKCContainer_00c17b70::GetItemByIndex(long) { return 0; }  long PKCContainer_00c17b70::GetCount() { return 0; }  void* PKCContainer_00c17b70::GetFirst() { return 0; }  void* PKCContainer_00c17b70::GetLast() { return 0; }  void PKCContainer_00c17b70::ForEach(void*) { }
PKCContainer_00c17b70::~PKCContainer_00c17b70() { }
static void* g_freed = 0; static int g_nFreed = 0; static int g_nTrees = 0; static void* g_treeDead = 0; static void* g_allocator = 0; static long g_nRoom = -1;
void __cdecl operator delete(void* block) { g_freed = block; ++g_nFreed; }
struct SBox { void* items[8]; long count; };
#define BOX (reinterpret_cast<SBox*>(PAllocator))
PKCTRRedblackTree::PKCTRRedblackTree(PKCTRAllocator* allocator) { g_allocator = allocator; PAllocator = reinterpret_cast<PKCTRAllocator*>(std::calloc(1, sizeof(SBox))); ++g_nTrees; }
PKCTRRedblackTree::~PKCTRRedblackTree() { g_treeDead = this; --g_nTrees; }
int PKCTRRedblackTree::IsArray() { return 0; }  int PKCTRRedblackTree::IsTree() { return 1; }  void PKCTRRedblackTree::MorphToArray(void*) { }  void PKCTRRedblackTree::MorphToTree(void*) { }
void PKCTRRedblackTree::Reserve(long count) { g_nRoom = count; }  void PKCTRRedblackTree::Add(void*, void* item) { BOX->items[BOX->count++] = item; }
void PKCTRRedblackTree::Remove(void*, void* item)
{
    for (long i = 0; i < BOX->count; ++i)
        if (BOX->items[i] == item) { for (long j = i + 1; j < BOX->count; ++j) BOX->items[j - 1] = BOX->items[j]; --BOX->count; return; }
}
void* PKCTRRedblackTree::Find(void*, const void*) { return 0; }  void* PKCTRRedblackTree::FindByKey(void*, const void*) { return 0; }
void* PKCTRRedblackTree::GetItemByIndex(long index) { return index >= 0 && index < BOX->count ? BOX->items[index] : 0; }  long PKCTRRedblackTree::GetCount() { return BOX->count; }
void* PKCTRRedblackTree::GetFirst() { return BOX->count ? BOX->items[0] : 0; }  void* PKCTRRedblackTree::GetLast() { return 0; }  void PKCTRRedblackTree::ForEach(void*) { }
template <class T> void PKCTRList<T>::MorphToArray() { }
template <class T> void PKCTRList<T>::MorphToTree() { }
template <class T> T* PKCTRList<T>::Find(const T*) { return 0; }
template <class T> void PKCTRList<T>::Remove(T* item) { m_pImpl->Remove(this, item); }
template <class T> void PKCTRList<T>::Add(T* item) { m_pImpl->Add(this, item); }
template <class T> void PKCTRList<T>::ForEach(void* visitor) { m_pImpl->ForEach(visitor); }
template <class T> T* PKCTRList<T>::GetFirst() { return static_cast<T*>(m_pImpl->GetFirst()); }
template <class T> T* PKCTRList<T>::GetLast() { return static_cast<T*>(m_pImpl->GetLast()); }
template <class T> T* PKCTRList<T>::GetItemByIndex(long index) { return static_cast<T*>(m_pImpl->GetItemByIndex(index)); }
template <class T> void PKCTRList<T>::Reserve(long count) { m_pImpl->Reserve(count); }
template <class T> long PKCTRList<T>::GetCount() { return m_pImpl->GetCount(); }
template <class T> int PKCTRUnkeyedList<T>::IsEqual(const void*, const void*) const { return 0; }
template <class T> int PKCTRUnkeyedList<T>::IsLess(const void*, const void*) const { return 0; }
template <class T> int PKCTRUnkeyedList<T>::IsKeyEqual(const void*, const void*) const { return 0; }
template <class T> void PKCTRUnkeyedList<T>::TransferAllFrom(PKCTRList<T>*) { }
template <class T, class V, const V& (T::*Getter)() const> int PKCTRMultiKeyedList<T, V, Getter>::IsEqual(const void*, const void*) const { return 0; }
template <class T, class V, const V& (T::*Getter)() const> int PKCTRMultiKeyedList<T, V, Getter>::IsLess(const void*, const void*) const { return 0; }
template <class T, class V, const V& (T::*Getter)() const> int PKCTRMultiKeyedList<T, V, Getter>::IsKeyEqual(const void*, const void*) const { return 0; }
template <class T, class V, const V& (T::*Getter)() const> int PKCTRMultiKeyedList<T, V, Getter>::IsKeyLess(const void*, const void*) const { return 0; }
template <class T, class V, const V& (T::*Getter)() const> void PKCTRMultiKeyedList<T, V, Getter>::TransferAllFrom(PKCTRList<T>*) { }
template <class T, class V, const V& (T::*Getter)() const> T* PKCTRMultiKeyedList<T, V, Getter>::FindByKey(const V&) { return 0; }
static char g_text[512]; static char g_nil[1]; char* _afxPchNil = g_nil; static int g_nBreaks = 0, g_nDead = 0, g_nHook = 0; static char* g_hook = 0;
CString& __fastcall CString::operator<<(const char* text) { std::strcat(g_text, text); return *this; }
CString& __fastcall CString::operator<<(long value) { char number[16]; std::sprintf(number, "%ld", value); std::strcat(g_text, number); return *this; }
CString::~CString() { ++g_nDead; if (g_nBreaks) g_nBreaks += 100; }      // the text is gone before the debugger stops
CDebugBreak::CDebugBreak() { ++g_nBreaks; }
static void __fastcall Hook(const char* text) { ++g_nHook; g_hook = const_cast<char*>(text); if (g_nDead) g_nHook += 100; }
PFNASSERTHOOK g_pfnAssertHook = 0;
static int Check()
{
    typedef PKCTRUnkeyedList<CStreamSoundBank> TBase; static CSoundSystemList& list = *new CSoundSystemList(0);
    if (list.TBase::IsKeyLess(&list, &list) != 0 || g_nBreaks != 1 || g_nDead != 1 || g_nHook != 0) return 1;
    if (std::strcmp(g_text, "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCTRList.h(44) : Error: Cannot resolve access to a key object in a list!\n")) return 2;
    g_text[0] = 0; g_nBreaks = 0; g_nDead = 0; g_pfnAssertHook = Hook;
    if (list.TBase::IsKeyLess(0, 0) != 0 || g_nBreaks != 1 || g_nDead != 1 || g_nHook != 1 || g_hook != g_nil) return 3;
    return 0;
}
int main()
{
    int step = Check();
    if (step) { std::printf("00c0a300 FAIL step %d\n", step); return 1; }
    std::printf("00c0a300_TEST PASS\n");
    return 0;
}
