// Leaf: ListNodeOwner_004301c9::AllocateNode(unsigned long)
// The owner stands in ecx, the one stack argument (`ret 4`) is not read: a member function of the caller's node owner (0x004301C9).
#pragma optimize("s", on)
#include <cstdlib>
struct ListNodeOwner_004301c9 {
    void** AllocateNode(unsigned long unused);
};
void** ListNodeOwner_004301c9::AllocateNode(unsigned long)
{
    *(unsigned long*)this &= 0;
    *(void**)this = std::malloc(0x18);
    return (void**)this;
}
