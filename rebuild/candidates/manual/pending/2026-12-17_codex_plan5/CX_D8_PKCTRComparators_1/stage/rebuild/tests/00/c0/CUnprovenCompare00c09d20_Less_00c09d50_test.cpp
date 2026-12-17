#include <cstdio>
// Behaviour model: unsigned less-than of the getter values through a member pointer.
struct O { unsigned long v; const unsigned long& GetKey() const { return v; } };
template <const unsigned long& (O::*G)() const> struct C { int IsLess(const O* a, const O* b) const { unsigned long x = (a->*G)(); return x < (b->*G)(); } };
int main()
{
    O a = { 5 }, b = { 5 }, c = { 0xfffffff0UL }; C<&O::GetKey> cmp;
    if (cmp.IsLess(&a, &b) != 0 || cmp.IsLess(&a, &c) != 1 || cmp.IsLess(&c, &a) != 0) { std::printf("00c09d50_TEST FAIL\n"); return 1; }
    std::printf("00c09d50_TEST PASS\n");
    return 0;
}