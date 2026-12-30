// CArray<std::pair<unsigned long, CAnimationEntry> >::DeallocateMemory() -- give the array's storage back: clear, then swap with an empty array, whose destructor frees the block
// Leaf: ?DeallocateMemory@?$CArray@U?$pair@KVCAnimationEntry@@@std@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E3170, length 123 bytes (+ int3 padding); the only caller is CArray<..>::DeallocateUnusedMemory 0x005E3920.
// Callees: the element copy-down 0x005E18B0 (of clear), the range destroy 0x00454404, free 0x00BFEA14.
// Thin row: the file of its caller 0x005E3920 makes the function.
#include "../src/compiled/00/5e/CArraystdpairunsignedlongCAnimationEntry_DeallocateUnusedMemory_005e3920.cpp"
