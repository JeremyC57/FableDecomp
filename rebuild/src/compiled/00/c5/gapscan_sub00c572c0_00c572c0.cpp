// CSalOutput::CreateReverbBuffer(unsigned int) -- the base default of the retail-only slot 4: no reverb buffer, false.
// Leaf: ?CreateReverbBuffer@CSalOutput@@UAE_NI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C572C0, 5 bytes: `xor al,al ; ret 4`.
// Name: descriptive (style); resolves T3 nf404. The image references this body from six places, each slot 4 of a CSalOutput-family vftable:
//   0x012B8DE0 (CSalOutput 0x012B8DD0), 0x012B8E08 (CSalOutputDs 0x012B8DF8), 0x012B8EE4 (the OpenAL streaming output 0x012B8ED4), 0x012B8FDC (0x012B8FCC),
//   0x012B915C (CSalOutputKS 0x012B914C), 0x012B9184 (0x012B9174); nothing else (evidence/SLOT4_REFERENCES.txt). So it is the CSalOutput member the derived
//   classes inherit, under the slot name engine/CSalOutputKS.h (account B) declares: `virtual bool CreateReverbBuffer(unsigned int)`. Its one override is
//   CSalOutputDsReverb's (0x00C56D70), which creates the reverb send's buffer. The slot is absent from GameCODA SDK 2.10 and from every Fable PDB set.
//   Was ?Get@T@@QAE_NH@Z (shared stand-in).
// Model (NFB35 run ds3): engine/CSalOutputKS.h unchanged (FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23 declares the slot).
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "engine/CSalOutputKS.h"

bool CSalOutput::CreateReverbBuffer(unsigned int)
{
    return false;
}
