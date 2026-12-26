// SThemeRequest::~SThemeRequest() -- destroys the file name at +0x04
// Leaf: ??1SThemeRequest@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C162A0, 8 bytes: `add ecx,4 ; jmp 0x00C167C0`.
// Naming (kit C_PKTABLES_7): the self was ?_Cons_val_fwd@AllocOuter@@QAEXPAUPair@@0@Z. Descriptive: libpk has no PDB or RTTI. The code destroys what the music system plays next: the local of 0x00C161A0
//   (unwind code 0x01211CA9) and the member at +0x320 of the instance manager (unwind code 0x01213AD9 of its constructor 0x00C2D2F0 and 0x01213B0A of its destructor 0x00C2D3B0).
// Place: the class has no destructor of its own; VC7.1 makes this one for the member at +0x04. 0x00C161A0 has it expanded at 0x00C1624B and 0x00C2D3B0 at 0x00C2D3E7; only the three unwind rows refer to 0x00C162A0 itself.
#include "libpk/CInstanceManager.h"

namespace {   // Fidelity: scaffolding, not retail
void EmitRequestDestructor(SThemeRequest* request)
{
    request->SThemeRequest::~SThemeRequest();
}
}
