// CEnvironment::GetSnowStrength() const -- the blended weather theme's snow strength
// Leaf: ?GetSnowStrength@CEnvironment@@QBEMXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006B2BE0: fld dword ptr [ecx+1C0h] ; ret (the GetRainStrength 0x006B2BD0 twin).
// Header port (NF548, 2026-11-30; PLAN2 P5a, NF524 port_onto_header / R522-7): the stand-in C006b2be0::M replaced by the shared
//   engine/CEnvironment.h in the form of the landed sibling 0x006B2BD0 (WEATHERSCALERS: SnowStrength +0x1C0, a descriptive member name
//   there) with the header's declaration of FABLE_RETAIL_CREATEFISH_PASS29 (the opt-in of the landed caller 0x007B1A30); defined on the
//   real class in the Ego_r.pdb / FableWin.pdb spelling ?GetSnowStrength@CEnvironment@@QBEMXZ, which the table already binds to this
//   address (witness 0x007B1A30). Was ?M@C006b2be0@@QAEMXZ.
#define FABLE_RETAIL_CREATEFISH_PASS29
#define FABLE_RETAIL_CENVIRONMENT_WEATHERSCALERS
#include "engine/CEnvironment.h"
float CEnvironment::GetSnowStrength() const
{
    return SnowStrength;
}
