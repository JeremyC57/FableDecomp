// C3DMeshFileMaterialChunk::ResetParams() -- clear the flag byte (+0x30), set the three colours (+0x34, +0x38, +0x3c) to opaque black and zero the three words after them (+0x40..+0x48)
// Leaf: ?ResetParams@C3DMeshFileMaterialChunk@@AAEXXZ
// Naming (R1, 2026-12-24): the self was ?ResetParams@CShadowColourState_00ac0250@@QAEXXZ.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AC0250, length 89 bytes (+ int3 padding). No callees.
// The chunk label "CInputProcessJumpingAndRolling::Init" is propagated (an engine module; eax is not `this` on return, so not a constructor).
// Shape: one `push ecx` frame slot holds each CRGBColour(0, 0, 0, 255) temporary in turn -- the inline four-channel Set stores R, G, B, A
// into the D3DCOLOR byte order (+2, +1, +0, +3; the landed 0x005BA48A model) and the dword is reloaded into esi/edx for the member
// store; the byte clear and the three word clears come from the shared zero register.
#define FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK
#define FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK_RESETPARAMS_ONE
#define FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK_METHODS
#include "fable_compiler.h"
#include "engine/C3DMeshFileMaterialChunk.h"
void C3DMeshFileMaterialChunk::ResetParams()
{
    TwoSided = false;
    Ambient = CRGBColour(0, 0, 0, 255);
    Diffuse = CRGBColour(0, 0, 0, 255);
    Specular = CRGBColour(0, 0, 0, 255);
    Shiny = 0.0f;
    ShinyStrength = 0.0f;
    Transparency = 0.0f;
}