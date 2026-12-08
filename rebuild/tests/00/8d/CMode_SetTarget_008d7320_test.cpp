#include <cstdio>
struct PB { virtual void v00() {} void* p; PB() : p(0) {} ~PB() {} void* Get() { return p; } void Set(void* x) { p = x; } };
struct P : PB { virtual void v00() {} P() : PB() {} };
struct CThingCreatureBase { int id; };
// behaviour copy of NCreatureMode::CModeJackOfBladesFlash::SetTarget(CThingCreatureBase&): PTarget = &target through a temporary pointer
struct X { unsigned char pad[0x34]; PB t; void SetTarget(CThingCreatureBase& v) { P tmp; tmp.Set(&v); t.Set(tmp.Get()); } };
int main()
{
    CThingCreatureBase v; X x; x.SetTarget(v); if (x.t.Get() != &v) { std::printf("008d7320_TEST FAIL\n"); return 1; }

    std::printf("008d7320_TEST PASS\n");
    return 0;
}