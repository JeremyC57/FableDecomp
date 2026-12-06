// Behaviour test for 0x005297F0 CThingPhysical::PeekPMaterial() const: the by-value result is a null pointer in the caller's slot.
#include <cstdio>
struct Ptr { void* Object; Ptr() : Object(0) {} };
struct CThingPhysicalModel { virtual Ptr PeekPMaterial() const { return Ptr(); } };
int main()
{
    CThingPhysicalModel t; Ptr p; p.Object = &t; p = t.PeekPMaterial();
    if (p.Object != 0) { std::printf("005297f0_TEST FAIL\n"); return 1; }
    std::printf("005297f0_TEST PASS\n");
    return 0;
}
