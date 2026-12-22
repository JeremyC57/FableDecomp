// CMemAllocator::Free() -- strmbase amfilter.cpp: nothing to do, the memory is deleted in the destructor by ReallyFree
// Leaf: ?Free@CMemAllocator@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CAA3B0, 1 byte (`ret`).
// Name: slot 4 of CMemAllocator's primary vftable 0x012BF83C (its only reference), between the deleting destructor 0x00CABC60 and the landed
//   CMemAllocator::Alloc 0x00CAC640; amfilter.h declares `virtual void Free(void) PURE` and `virtual HRESULT Alloc(void)` in that order. The vendor
//   object amfilter.obj holds ?Free@CMemAllocator@@MAEXXZ with this byte.
class CMemAllocator {                           // amfilter.h; only the member defined here
protected:
    virtual void Free();
};
void CMemAllocator::Free()
{
}
