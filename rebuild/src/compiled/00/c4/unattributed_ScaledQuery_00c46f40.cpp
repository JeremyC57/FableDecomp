// CAmbientSource::GetVolume() -- the gain of the channel at +0x04 times the gain at +0x10 of the emitter at +0x00
// Leaf: ?GetVolume@CAmbientSource@@QAEMXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C46F40, oracle length 18 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
// The manifest label for this body is propagated and is not trusted. The definition is a channel: GetGain 0x00C38510 reads the ramp at +0x0C of it, where the
//   constructor 0x00C38570 of CSoundAtmosChannel sets one up. The factor is the emitter's m_gain at +0x10 (libpk/CSoundEmitter.h).
//
// Retail bytes:  push esi ; mov esi,ecx ; mov ecx,[esi+4] ; call GetGain ; mov eax,[esi] ; fmul dword ptr [eax+10h] ; pop esi ; ret
#define FABLE_RETAIL_CSOUNDATMOSCHANNEL_GETGAIN
#define FABLE_RETAIL_CSOUNDEMITTER_LIFETIME
#define FABLE_RETAIL_CAMBIENTSOURCE_LIFETIME
#include "libpk/CSoundEmitter.h"

float CAmbientSource::GetVolume()
{
    return static_cast<CSoundAtmosChannel*>(m_pDefinition)->GetGain() * m_pOwner->m_gain;
}
