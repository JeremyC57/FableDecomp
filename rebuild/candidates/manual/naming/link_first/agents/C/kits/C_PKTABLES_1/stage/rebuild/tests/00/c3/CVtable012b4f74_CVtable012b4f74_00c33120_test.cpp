// Behaviour test for ~CSalBufferBase (0x00C33120); runs the row's own code: Release on the object, then the base destructor. The scalar
// deleting destructor of the same unit frees with CodaFree when bit 0 of its argument is set.
#include <cstdio>
#include "../src/compiled/00/c3/CVtable012b4f74_CVtable012b4f74_00c33120.cpp"      // the row's own code
static long g_step, g_close, g_base, g_free, g_other; static void* g_self; static void* g_freed; static void** g_table;
void CSalBufferBase::Release() { g_close = ++g_step; g_self = this; g_table = *reinterpret_cast<void***>(this); }   // the class's own table, still in place here
CCodaRefCounter::~CCodaRefCounter() { g_base = ++g_step; }
void CCodaRefCounter::Release() { }
int CSalBufferBase::SetLocalDesc(const _CBUFFERDESC&) { return 0; }
int CSalBufferBase::SetRemoteDesc(const _CBUFFERDESC&) { return 0; }
CCodaObject::~CCodaObject() { }
CCodaObjectBase::~CCodaObjectBase() { }
extern "C" void __cdecl CodaFree(void* p) { g_free = ++g_step; g_freed = p; }
void __cdecl operator delete(void*) { ++g_other; }
#define CHECK(e) if (!(e)) { std::printf("00c33120 FAIL: %s\n", #e); return 1; }
int main()
{
    static void* object[8]; CSalBufferBase* p = reinterpret_cast<CSalBufferBase*>(object);
    p->CSalBufferBase::~CSalBufferBase();
    CHECK(g_close == 1 && g_base == 2 && g_step == 2 && g_self == object && g_table != 0);
    // slot 0 of the class table: the scalar deleting destructor
    typedef void* (__fastcall *SDeletingDestructor)(void* self, int, unsigned int flags);
    g_step = 0; void* self = object; SDeletingDestructor d; *reinterpret_cast<void**>(&d) = g_table[0]; g_close = g_base = 0;
    CHECK(d(self, 0, 0) == self && g_close == 1 && g_base == 2 && g_free == 0);
    CHECK(d(self, 0, 1) == self && g_close == 3 && g_base == 4 && g_free == 5 && g_freed == self && g_other == 0);
    std::printf("00c33120_TEST PASS\n");
    return 0;
}
