// std::allocator<CTCInventory::CContextSensitiveItem>::allocate(size_t n, const void*) -- n ? malloc(n * sizeof(T)) : 0 (12-byte element)
// Leaf: ?allocate@?$allocator@VCContextSensitiveItem@CTCInventory@@@std@@QAEPAVCContextSensitiveItem@CTCInventory@@IPBX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00592260, 28 bytes, thiscall `ret 8`; size-optimised TU.
// Identity: called by std::vector<CTCInventory::CContextSensitiveItem>::_M_insert_overflow 0x00593F39.
// Form: explicit instantiation on stlport/fable_containers.h, as the landed 0x005C0436.
// Option S thin row: the landed unit 0x00593F39 emits this member as a pick-any COMDAT; it is included with no code of its own.
#include "../src/compiled/00/59/stdvectorCContextSensitiveItem_Minsertoverflow_00593f39.cpp"
