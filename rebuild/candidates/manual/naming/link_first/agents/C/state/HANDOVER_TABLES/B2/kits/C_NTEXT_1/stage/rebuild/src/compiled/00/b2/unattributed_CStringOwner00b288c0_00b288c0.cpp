// CEngineComponentParams::CEngineComponentParams() -- constructs the interpolation info; the other members stay as they are
// Leaf: ??0CEngineComponentParams@@QAE@XZ
// Name: FableWin.pdb and Ego_d.pdb. Retail: Fable.exe (TLC, VC7.1) @ 0x00B288C0, 15 bytes.
// The one class of Ego_r.pdb with a CEngineInterpolationInfo at +0x04 (constructor 0x0042FA30).
#define FABLE_RETAIL_CENGINECOMPONENTPARAMS_INTERPOLATIONINFO
#include "engine/CEngineComponentRenderParams.h"

namespace {
// Fidelity: scaffolding, not retail (never called): an array takes the address of the constructor, so the unit writes it.
CEngineComponentParams* MakeThree()
{
    return new CEngineComponentParams[3];
}
}
