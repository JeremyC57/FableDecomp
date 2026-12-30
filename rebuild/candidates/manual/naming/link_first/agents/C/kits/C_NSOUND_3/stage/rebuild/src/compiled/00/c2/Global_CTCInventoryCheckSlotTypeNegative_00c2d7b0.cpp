// CAudioFormat::CheckPlayable() -- 0 for a plain or unknown codec, -1 for the codecs 1 and 2.
// Leaf: ?CheckPlayable@CAudioFormat@@QAEJXZ
// Name: descriptive (libpk has no PDB or RTTI).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2D7B0, 22 bytes: movzx eax,word ptr [ecx+0Eh] ; sub eax,0 ; je ; dec eax ; je ; dec eax ; jne ; or eax,-1 ; ret ; xor eax,eax ; ret.
#define FABLE_RETAIL_CAUDIOFORMAT_CHECKPLAYABLE_DECL
#include "libpk/CAudioFormat.h"

long CAudioFormat::CheckPlayable()
{
    switch (m_codec) {
    case 0:  return 0;
    case 1:  return -1;
    case 2:  return -1;
    default: return 0;
    }
}
