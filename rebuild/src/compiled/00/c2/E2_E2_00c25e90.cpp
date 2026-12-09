// CFader::~CFader() -- empty out-of-line destructor (a lone `ret`)
// Leaf: ??1CFader@@QAE@XZ
// Name (run sndown, R-NFB20-2 (b), 2026-12-09; was the placeholder ?M@C00c25e90@@QAEXXZ, catalog _global::Nop_ret0_00c25e90): its only
//   references are ~CSoundEventManager 0x00C13470 (call 0x00C13555, on the +0x7D8 fader, binding was ??1CMember7D8_00c13470@@QAE@XZ) and
//   the two unwinds 0x01211642 (of the ctor 0x00C11D00, which builds that fader with CFader::CFader 0x00C26010) and 0x0121181E (jmp).
//   CFader is the libpk fader (libpk/CFader.h, descriptive: libpk has no PDB or RTTI); the class has no other destructor copy.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C25E90, 1 byte: `ret`.
#define FABLE_RETAIL_CFADER_CTOR_DTOR
#include "libpk/CFader.h"

CFader::~CFader()
{
}
