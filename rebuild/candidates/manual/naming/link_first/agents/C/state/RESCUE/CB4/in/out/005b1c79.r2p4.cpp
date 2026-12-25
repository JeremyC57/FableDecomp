// Leaf: ListNodeOwner_005b20f5::AllocateNode(unsigned long)
// The owner stands in ecx, the one stack argument (`ret 4`) is not read: a member function of the caller's node owner (0x005B20F5).
#pragma optimize("s", on)
#include <cstdlib>
struct ListNodeOwner_005b20f5 {
    void** AllocateNode(unsigned long unused);
};
void** ListNodeOwner_005b20f5::AllocateNode(unsigned long)
{
    *(unsigned long*)this &= 0;
    *(void**)this = std::malloc(0x1c);
    return (void**)this;
}
