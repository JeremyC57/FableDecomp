// Behaviour test for 0x00C32BA0: PKCTRArray::PKCTRArray clears its three fields, then makes room for the capacity it is given.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include "../src/compiled/00/c3/CActionParamString_CActionParamString_00c32ba0.cpp"
static long* Raw(void* object) { return static_cast<long*>(object); }      // Entries is word 1, Capacity 2, Count 3
static int g_nCalls = 0; static long g_nRoom = 0, g_nBefore = 0;
int PKCTRArray::IsArray() { return 0; }  int PKCTRArray::IsTree() { return 0; }  void PKCTRArray::MorphToArray(void*) { }  void PKCTRArray::MorphToTree(void*) { }  void PKCTRArray::Reserve(long count) { ++g_nCalls; g_nRoom = count; g_nBefore = (Entries != 0) + Capacity + Count; Capacity = count; }
void PKCTRArray::Add(void*, void*) { }  void PKCTRArray::Remove(void*, void*) { }  void* PKCTRArray::Find(void*, const void*) { return 0; }  void* PKCTRArray::FindByKey(void*, const void*) { return 0; }
void* PKCTRArray::GetItemByIndex(long) { return 0; }  long PKCTRArray::GetCount() { return 0; }  void* PKCTRArray::GetFirst() { return 0; }  void* PKCTRArray::GetLast() { return 0; }  void PKCTRArray::ForEach(void*) { }
PKCTRArray::~PKCTRArray() { }
static int Check()
{
    static long raw[6]; std::memset(raw, 0x5a, sizeof raw);
    PKCTRArray* array = new (raw) PKCTRArray(12);
    if (g_nCalls != 1 || g_nRoom != 12) return 1;
    if (g_nBefore != 0) return 2;
    if (Raw(array)[1] != 0 || Raw(array)[2] != 12 || Raw(array)[3] != 0) return 3;
    if (raw[4] != 0x5a5a5a5a) return 4;
    return 0;
}
int main()
{
    int step = Check();
    if (step) { std::printf("00c32ba0_TEST FAIL step %d\n", step); return 1; }
    std::printf("00c32ba0_TEST PASS\n");
    return 0;
}
