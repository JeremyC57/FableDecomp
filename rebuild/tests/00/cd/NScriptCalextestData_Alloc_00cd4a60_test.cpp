#include <cstdio>
// Behaviour of NScript::CalextestData::Alloc: a new 4-byte object whose vftable is in place (base ctor ran), or null.
struct Base { int m_set; Base() : m_set(7) {} virtual ~Base() {} virtual int Kind() const { return 0; } };
struct D : Base { virtual int Kind() const { return 1; } };
static Base* Alloc() { return new D; }
int main()
{
    Base* b = Alloc();
    if (!b || b->m_set != 7 || b->Kind() != 1) { std::printf("00cd4a60_TEST FAIL\n"); return 1; }
    delete b;
    std::printf("00cd4a60_TEST PASS\n");
    return 0;
}