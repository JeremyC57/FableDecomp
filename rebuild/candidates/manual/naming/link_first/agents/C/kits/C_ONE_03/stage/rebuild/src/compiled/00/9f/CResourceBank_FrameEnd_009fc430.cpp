// CResourceBank::FrameEnd()
// Leaf: ?FrameEnd@CResourceBank@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009FC430, oracle length 15 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
//
// Retail bytes:  inc [ecx+30h] ; xor eax,eax ; mov [ecx+3Ch],eax ; inc [ecx+6Ch] ; mov [ecx+78h],eax ; ret
// PDB CResourceBank: +0x04 CResourceList ResourceList, +0x40 CResourceList LoadingQueue (0x3C bytes
// each). engine/CResourceList.h: +0x2C ulong CurrentFrame, +0x38 ulong UnloadedThisFrame. Both lists
// step their frame counter and clear this frame's unload tally.
// Unit: the function stands in the file of CResourceList::FrameEnd 0x009FC150, which is included below (no code of its own). Written out on the
//   bank, the four statements hoist both loads above the stores (23 bytes); the expanded member keeps retail's `inc [mem]` pairs.
#include "../src/compiled/00/9f/CResourceList_FrameEnd_009fc150.cpp"
