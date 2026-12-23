// Behaviour test for 0x00C17AF0, slot 14 of the interface's own table: the object gets that table, and is freed only when bit 0 of the flags is set.
#include <cstdio>
#include <cstdlib>
#include "../src/compiled/00/c1/CPixelShaderData_CPixelShaderData_00c17b10.cpp"
static void* g_freed[8]; static int g_nFreed = 0;
void* __cdecl operator new(unsigned int size) { return std::malloc(size); }
void __cdecl operator delete(void* block) { if (block && g_nFreed < 8) g_freed[g_nFreed++] = block; }        // records the block and keeps it, so it can be looked at
int PKCTRMorphable::IsArray() { return 0; }  int PKCTRMorphable::IsTree() { return 0; }  void PKCTRMorphable::MorphToArray(void*) { }  void PKCTRMorphable::MorphToTree(void*) { }  void PKCTRMorphable::Reserve(long) { }
void PKCTRMorphable::Add(void*, void*) { }  void PKCTRMorphable::Remove(void*, void*) { }  void* PKCTRMorphable::Find(void*, const void*) { return 0; }  void* PKCTRMorphable::FindByKey(void*, const void*) { return 0; }
void* PKCTRMorphable::GetItemByIndex(long) { return 0; }  long PKCTRMorphable::GetCount() { return 0; }  void* PKCTRMorphable::GetFirst() { return 0; }  void* PKCTRMorphable::GetLast() { return 0; }  void PKCTRMorphable::ForEach(void*) { }
PKCTRMorphable::PKCTRMorphable(long) : Implementation(0) { }      // the real one is 0x00C185B0
struct CRecorder : PKCContainer_00c17b70 {                // a container that counts its own end
    virtual int IsArray() { return 0; } virtual int IsTree() { return 0; } virtual void MorphToArray(void*) { } virtual void MorphToTree(void*) { } virtual void Reserve(long) { }
    virtual void Add(void*, void*) { } virtual void Remove(void*, void*) { } virtual void* Find(void*, const void*) { return 0; } virtual void* FindByKey(void*, const void*) { return 0; }
    virtual void* GetItemByIndex(long) { return 0; } virtual long GetCount() { return 0; } virtual void* GetFirst() { return 0; } virtual void* GetLast() { return 0; } virtual void ForEach(void*) { }
    virtual ~CRecorder() { ++g_nEnded; }
    static int g_nEnded;
};
int CRecorder::g_nEnded = 0;
static void** TableOf(void* object) { return *(void***)object; }
static int Check()
{
    CRecorder* r = new CRecorder;
    r->PKCContainer_00c17b70::~PKCContainer_00c17b70();                // the object has the interface's table now
    void** base = TableOf(r);
    PKCContainer_00c17b70* asBase = r;
    asBase->~PKCContainer_00c17b70();                                  // its slot 14 with flags 0
    if (g_nFreed != 0 || TableOf(r) != base) return 1;
    delete asBase;                                                     // its slot 14 with flags 1
    if (g_nFreed != 1 || g_freed[0] != r) return 2;
    if (CRecorder::g_nEnded != 0 || TableOf(r) != base) return 3;
    return 0;
}
int main()
{
    int step = Check();
    if (step) { std::printf("00c17af0_TEST FAIL step %d\n", step); return 1; }
    std::printf("00c17af0_TEST PASS\n");
    return 0;
}
