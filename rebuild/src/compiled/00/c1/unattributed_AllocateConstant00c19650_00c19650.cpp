// Leaf: ?Allocate@PKCTRAllocator@@UAEPAXXZ
// Retail 0x00C19650. PKCTRAllocator::Allocate. Slot 1 at 012b2f60. Allocates 20 bytes, the size of one tree node. The allocator in 00c18e20 declares this slot.
class PKCTRAllocator { public:
    virtual void Free(void* block);
    virtual void* Allocate();                         // the result is returned: VC then cleans the slot with `add esp, 4` rather than `pop ecx`
};

void* PKCTRAllocator::Allocate()
{
    return operator new(0x14);
}