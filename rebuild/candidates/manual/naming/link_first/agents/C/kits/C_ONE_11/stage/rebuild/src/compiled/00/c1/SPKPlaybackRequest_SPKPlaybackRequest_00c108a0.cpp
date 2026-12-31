// Leaf: ??0SPKPlaybackRequest@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C108A0, 35 bytes, thiscall, plain `ret` (returns `this`).
// Identity: libpk (0x00C08AE0..0x00C40000: no PDB names, no RTTI), so the class and member names are descriptive. The only
//   caller 0x00C12B70 builds the record in a 0x28-byte stack local and then fills its words (+0x0, +0x1c and the float
//   block) before handing it on. The catalog label `pair<unsigned_long,C3DMeshVolume>` is propagated from the byte-similar
//   0x00A327E0 and wrong.
// Shape: member-init list in declaration order; the id store is scheduled between the `lea ecx` and the call.
// The embedded position is a CSoundPosition; its constructor is 0x00C20390.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#include "libpk/CSoundPlayParameters.h"
#include "libpk/CPKVoiceParams.h"
#include "libpk/CSoundPosition.h"
#include "libpk/CSoundEventStartParams.h"

SPKPlaybackRequest::SPKPlaybackRequest() : Is3D(0), m_userData(0), m_callback(0)
{
}
