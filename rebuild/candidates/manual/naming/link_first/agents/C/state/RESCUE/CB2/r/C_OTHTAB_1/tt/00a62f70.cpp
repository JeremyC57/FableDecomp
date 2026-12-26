// Behaviour test for CMovableResourceMemoryPool::CanMoveResource (0x00A62F70); runs the row's own code: no resource, no move; else the answer of the
// resource's CanRelocateData for the same distance.
#include "Z:/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_OTHTAB_1/e/00a62f70.cpp"
#include <cstdio>

bool CMovableResource::CanRelocateData(long) const { return false; }
unsigned long CMovableResource::Verify() const { return 0; }
struct Impl : CMovableResource {
    mutable long seen;
    Impl() : seen(-1) {}
    virtual void RelocateData(long, void*, void*, long) { }
    virtual bool CanRelocateData(long distance) const { seen = distance; return distance > 10; }
};
struct Pool : CMovableResourceMemoryPool { bool Ask(void* resource, long distance) { return CMovableResourceMemoryPool::CanMoveResource(resource, distance); } };   // the member is protected

int main()
{
    static unsigned long memory[sizeof(CMovableResourceMemoryPool) / 4];   // no pool is made: the function reads no member
    Pool* pool = reinterpret_cast<Pool*>(memory);
    bool r0 = pool->Ask(0, 99);
    Impl a; CMovableResource* resource = &a;
    bool r1 = pool->Ask(resource, 42);
    bool r2 = pool->Ask(resource, 5);
    if (r0 == false && r1 == true && r2 == false && a.seen == 5) {
        printf("CANMOVE_OK\n");
        return 0;
    }
    printf("CANMOVE_FAIL r0=%d r1=%d r2=%d seen=%ld\n", r0, r1, r2, a.seen);
    return 1;
}
