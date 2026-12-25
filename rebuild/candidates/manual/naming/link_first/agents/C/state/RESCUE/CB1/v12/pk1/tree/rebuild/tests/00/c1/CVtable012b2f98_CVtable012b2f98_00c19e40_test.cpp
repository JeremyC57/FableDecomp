#include <cstdio>
// Behaviour model of 0x00C19E40: root polymorphic class keeping its one argument.
struct PKCEventTriggers {
    virtual long Kind() const { return 1; }
    void* m_pOwner;
    PKCEventTriggers(void* owner) : m_pOwner(owner) {}
};
int main()
{
    int owner = 5;
    PKCEventTriggers o(&owner);
    if (o.m_pOwner != &owner || o.Kind() != 1) { std::printf("00c19e40_TEST FAIL\n"); return 1; }
    std::printf("00c19e40_TEST PASS\n");
    return 0;
}