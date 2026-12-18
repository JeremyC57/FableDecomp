// Leaf: ?Free@PKCTRAllocator@@UAEXPAX@Z
// Retail 0x00C19640. PKCTRAllocator::Free. Slot 0 at 012b2f60. Deletes the supplied block. The allocator in 00c18e20 and 00c19340 declares this slot.
class PKCTRAllocator { public:
    virtual void Free(void* block);
    virtual void* Allocate();
};

void PKCTRAllocator::Free(void* block)
{
    delete static_cast<char*>(block);
}