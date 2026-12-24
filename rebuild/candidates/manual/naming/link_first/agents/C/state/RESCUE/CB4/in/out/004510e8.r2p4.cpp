#pragma optimize("s",on)
#include <cstdlib>

// The owner stands in ecx, the one stack argument (`ret 4`) is not read: a member function of the caller's node owner.
struct ListNodeOwner_00451916 {
    void** AllocateNode(unsigned long unused);
};
void** ListNodeOwner_00451916::AllocateNode(unsigned long)
{
    *(unsigned long*)this &= 0;
    *(void**)this = std::malloc(0x18);
    return (void**)this;
}