// CAudioResources::Init() -- sets the default reverb parameters
// Leaf: ?Init@CAudioResources@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1C220, 11 bytes: push 0x012B3238 ; call 0x00C1C210 ; ret
// Name: the one libpk/CAudioResources.h declares and the constructor 0x00C1C700 calls (descriptive, libpk has no PDB or RTTI).
// 0x012B3238: 84 bytes in .rdata in front of the class table 0x012B3290, one LHA::CReverbParameters (float Parameters[21] in FableWin and Ego_r). HEAD had
//   the address as a plain number.
#define FABLE_RETAIL_LHA_CENGINE_INTERFACE
#define FABLE_RETAIL_CAUDIORESOURCES_SETREVERBPARAMETERS
#include "engine/LHA_CEngine.h"
#include "libpk/CAudioResources.h"

static const LHA::CReverbParameters DefaultReverbParameters = { {        // 0x012B3238
    -10000.0f, -10000.0f, -10000.0f, 0.1f, 0.1f, 0.1f, -10000.0f,
    0.0f, -10000.0f, 0.0f, 0.1f, 0.0f, 0.0f, 0.075f,
    0.0f, 0.04f, 0.0f, 100.0f, 20.0f, 0.0f, 0.0f,
} };

void CAudioResources::Init()
{
    SetReverbParameters(DefaultReverbParameters);
}
