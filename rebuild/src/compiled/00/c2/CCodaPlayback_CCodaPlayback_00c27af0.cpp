// CCodaPlayback::CCodaPlayback() -- install the playback vtable and clear the two leading words and the CODA source pointer
// Leaf: ??0CCodaPlayback@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C27AF0, 20 bytes (`ret`, returns this). Descriptive names (no PDB or RTTI covers
//   the libpk audio library): the manifest's "SoundObject_Construct_c27af0" is propagated. The vtable 0x012B4034 holds
//   SetSourceProperty20 0x00C275E0, SetVolume 0x00C27620, ..., SetSourcePropertyFC 0x00C27670 and SetPosition 0x00C27550;
//   the constructor's address is taken at 0x00C23E63.
// Shape: `mov eax,ecx ; xor ecx,ecx` then the vptr and the three zero stores in member order; the remaining members
//   are left to the owner.
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#include "libpk/CCodaPlayback.h"

CCodaPlayback::CCodaPlayback()
    : PEvent(0), PSample(0), m_pSource(0)
{
}