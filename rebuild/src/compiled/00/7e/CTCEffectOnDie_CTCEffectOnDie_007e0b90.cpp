// CTCEffectOnDie::~CTCEffectOnDie() -- own vtable, destroy DeathSoundCriteria (+0x1c), then the CTCBase destructor (tail jump)
// Leaf: ??1CTCEffectOnDie@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007E0B90, length 25 bytes. Vtable 0x0126FEB4 (CTCEffectOnDie).
// Callees: CCharString::~CCharString @ 0x0099EAE0 (labelled "_Cons_val<...>", propagated), CTCBase::~CTCBase @ 0x00686830 (stores vtable
// 0x0125BE0C and jumps to CBase::~CBase; labelled "~CChunkedFileChunk", propagated).
// Layout from Ego_r.pdb CTCEffectOnDie (36 bytes): StartedNonRecoverableFadeout +0xc, Effect +0x10, Timer +0x14, FadeOutTimer +0x18,
// DeathSoundCriteria +0x1c, Pausable +0x20, Paused +0x21. Shape: an empty body; `mov ecx,esi ; pop esi ; jmp` into the base.
// TU: the destructor stands in the file of the constructor 0x007E0B50, as Fable.exe has it in line in the deleting destructor 0x007E0DB0 beside the class
//   table. That file is included with no code of its own.
#include "../src/compiled/00/7e/CTCEffectOnDie_CTCEffectOnDie_007e0b50.cpp"
