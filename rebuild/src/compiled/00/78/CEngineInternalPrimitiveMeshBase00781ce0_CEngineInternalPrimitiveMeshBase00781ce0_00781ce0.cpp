// CTCFlammable::~CTCFlammable() -- the compiler's: the fire points (std::__destroy_aux 0x007817B0, free), the def pointer, then ~CTCBase 0x00686830
// Leaf: ??1CTCFlammable@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00781CE0, 70 bytes.
// Implicit destructor (EXTRA_RULES 2026-12-19): Ego_r.pdb and FableWin.pdb flag ~CTCFlammable as compiler-generated, and retail stores no vftable of its own.
// Option S thin row (owner ruling 2026-11-24): the constructor 0x00780820 stores the vftable and its unit emits this function with the
//   retail bytes and call targets; it is included below with no code of its own and compiled with that unit's catalog flags.
#include "../src/compiled/00/78/CTCFlammable_CTCFlammable_00780820.cpp"
