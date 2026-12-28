// Behaviour test for 0x00B840A0: std::vector<CCountedPointer<CParticleSimulation> >::resize(n)
// It links the row's own object. Expected from the code of Fable.exe: new elements are null pointers without a count; elements that go give their reference back, those that stay keep theirs.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[512];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char g_object[0x400]; static bool g_on;                                             // the C library frees memory of its own before and after the test
static void Say(const char* what, void* p) { char b[32]; sprintf(b, "%s@%x ", what, (int)((char*)p - g_object)); strcat(g_log, b); }     // what happened, and the place in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* vector, void* edx, unsigned int n);
#pragma comment(linker, "/alternatename:@Function@12=?resize@?$vector@V?$CCountedPointer@VCParticleSimulation@@@@V?$allocator@V?$CCountedPointer@VCParticleSimulation@@@@@std@@@std@@QAEXI@Z")
struct Info { unsigned long RefCount; void (__fastcall* DeleteFunc)(void*); void* Data; }; struct Pointer { void* Data; Info* Count; }; struct Vector { Pointer* First; Pointer* Last; Pointer* End; };
static void __fastcall Never(void*) { CHECK(false); }
extern "C" void* __cdecl malloc(unsigned int); extern "C" void __cdecl free(void*);
void __cdecl operator delete(void*) { CHECK(false); }
int main()
{
    g_on = true;
    for (int room = 0; room < 2; ++room) for (int size = 0; size < 5; ++size) for (int n = 0; n < 9; ++n) {
        Vector v; static Info info[5]; static char data[5]; int i, space = room ? 12 : size; v.First = space ? (Pointer*)malloc(space * 8) : 0; v.Last = v.First + size; v.End = v.First + space;
        for (i = 0; i < 5; ++i) { info[i].RefCount = 3; info[i].DeleteFunc = Never; info[i].Data = data + i; }
        for (i = 0; i < size; ++i) { v.First[i].Data = data + i; v.First[i].Count = info + i; }
        Function(&v, 0, n); CHECK(v.Last - v.First == n && v.End >= v.Last);
        for (i = 0; i < n; ++i) CHECK(i < size ? v.First[i].Data == data + i && v.First[i].Count == info + i : !v.First[i].Data && !v.First[i].Count);
        for (i = 0; i < 5; ++i) CHECK(info[i].RefCount == (unsigned long)(i < size && i >= n ? 2 : 3));
        free(v.First);
    }
    g_on = false;
    printf(g_fails ? "00b840a0_TEST FAIL\n" : "PASS_00b840a0\n");
    return g_fails ? 1 : 0;
}
