// CTCNoise::~CTCNoise() -- implicit destructor: Creator, then the embedded Definition (CTCNoiseDef: the inline def-chain destructors down to ~CDefPointeeBase's vtable reset and ~CResource), then ~CTCBase
// Leaf: ??1CTCNoise@@UAE@XZ
// Option S thin row (owner ruling 2026-11-24) of 0x00749810: the unit of the constructor of CTCNoise. FableWin.pdb has both in tc_noise.obj: the constructor with its line (tc_noise.cpp 15), the destructor without any.
//   The row had local classes and a second constructor of its own before, strong against the real one.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (none).
#include "../src/compiled/00/74/CTCNoise_CTCNoise_00749810.cpp"
