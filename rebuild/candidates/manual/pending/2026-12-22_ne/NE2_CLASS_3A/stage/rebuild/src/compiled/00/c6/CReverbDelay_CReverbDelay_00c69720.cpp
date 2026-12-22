// CReverbDelay::CReverbDelay() -- constructor of the libpk reverb's late delay: the CReverbDspProcessor base (0x00C74420), then the CReverbDelay vtable 0x012B957C
// Leaf: ??0CReverbDelay@@QAE@XZ
// Naming wave 31 (family libpk): the reverb DSP base (vtable 0x012BF050; ctor 0x00C74420, virtual dtor 0x00C74450) is CReverbDspProcessor (DECISIONS_W30 D7:
//   libpk has no PDB / RTTI, vtable-address convention; was the descriptive CReverbDspProcessor, ??1CDspObject@@UAE@XZ)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C69720, 18 bytes (+ int3 padding), thiscall, returns `this`.
// Retail bytes:  push esi ; mov esi,ecx ; call CReverbDspProcessor::CReverbDspProcessor ; mov dword ptr [esi],012B957Ch ; mov eax,esi ; pop esi ; ret
// Identity (sweep1, 2026-10-25; follows FINDINGS chunk 444 "the libpk reverb (vtable 0x12B9594)" parts):
//   - 0x012B957C is the vtable of the landed CReverbDelay rows (agent444's CReverbDelay::Process 0x00C76B60, 0x14 bytes):
//     its only slot is the scalar deleting destructor 0x00C69780 around the destructor 0x00C69740;
//   - the reverb constructor 0x00C6A650 builds its +0x248 late delay with the same two stores inline (this out-of-line
//     copy has no remaining caller).
//   The landed C3DAnimationUtil::C3DAnimationUtil name is a propagated manifest label; descriptive names (libpk: no PDB/RTTI), agent444's classes.
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATFILTER_APPLY_PASS23
#include "engine/CReverbDspProcessor.h"

class CReverbDelay : public CReverbDspProcessor { // vtable 0x012B957C, 0x14 bytes
public:
    CReverbDelay();
    unsigned char _body[0x10];                          // +0x04 delay ring and read offset (agent444 layout)
};

CReverbDelay::CReverbDelay()
{
}
