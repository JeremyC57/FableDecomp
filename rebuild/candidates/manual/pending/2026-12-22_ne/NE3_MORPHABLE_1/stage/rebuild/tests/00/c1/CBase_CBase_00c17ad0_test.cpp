// Behaviour test for 0x00C17AD0 PKCContainer_00c17b70::~PKCContainer_00c17b70: it puts the interface's own table into the object and does nothing else.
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
    long* after = (long*)std::malloc(8); after[0] = 0; after[1] = 1234;
    void** own = TableOf(r);
    r->PKCContainer_00c17b70::~PKCContainer_00c17b70();
    void** base = TableOf(r);
    if (base == own) return 1;
    for (int i = 1; i < 14; ++i) if (base[i] != base[0]) return 2;     // slots 0 to 13 are one function, _purecall
    if (base[14] == base[0]) return 3;                                 // slot 14 is the deleting destructor
    if (CRecorder::g_nEnded != 0 || g_nFreed != 0) return 4;
    if (after[1] != 1234) return 5;
    return 0;
}
int main()
{
    int step = Check();
    if (step) { std::printf("00c17ad0_TEST FAIL step %d\n", step); return 1; }
    std::printf("PASS_00c17ad0\n");
    return 0;
}
