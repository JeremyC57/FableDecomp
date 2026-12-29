// Behaviour test for 0x009A6EE0 CCountedPointer<CDebugManager>::Reset(CDebugManager*), linked with the row object.
#include <cstdio>
#include <cstdlib>
class CDebugManager;
class CCPPointerInfo { public: unsigned long RefCount; void (__fastcall* DeleteFunc)(void*); void* Data; };
template <class T> class CCountedPointer { public: T* Data; CCPPointerInfo* Info; void Reset(T* data); };   // the row
static int g_new = 0, g_delete = 0, g_n = 0; static void* g_gone = 0;
void* __cdecl operator new(size_t size) { ++g_new; return malloc(size); }
void __cdecl operator delete(void* p) { ++g_delete; free(p); }
static void __fastcall Gone(void* data) { ++g_n; g_gone = data; }

int main()
{
    int a, b; CCountedPointer<CDebugManager> p = { 0, 0 };
    p.Reset((CDebugManager*)&a);
    bool ok = p.Data == (CDebugManager*)&a && p.Info && p.Info->RefCount == 1 && p.Info->Data == &a && p.Info->DeleteFunc && g_new == 1 && g_delete == 0;
    CCPPointerInfo* first = p.Info; first->DeleteFunc = Gone; first->RefCount = 2;
    p.Reset((CDebugManager*)&b);                                              // the first has another owner
    ok &= first->RefCount == 1 && g_n == 0 && g_delete == 0 && p.Data == (CDebugManager*)&b && p.Info != first && p.Info->RefCount == 1 && p.Info->Data == &b;
    p.Info->DeleteFunc = Gone;
    p.Reset(0);                                                               // the last owner of the second
    ok &= g_n == 1 && g_gone == &b && g_delete == 1 && g_new == 2 && p.Data == 0 && p.Info == 0;
    std::printf(ok ? "009a6ee0_TEST PASS\n" : "009a6ee0_TEST FAIL\n");
    return ok ? 0 : 1;
}
