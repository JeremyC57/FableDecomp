// CEngineInternalPrimitiveBase::SetCurrentInterpolateInfo(const CEngineInterpolationInfo& info) -- copy the frame's interpolation info (112 bytes) into the class static
// Leaf: ?SetCurrentInterpolateInfo@CEngineInternalPrimitiveBase@@SIXABVCEngineInterpolationInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B31D10, length 19 bytes. Callees: (none). No caller is left in retail; CEnginePrimitiveRenderer::FrameStart 0x00B32660 has it expanded.
// Name: FableWin.pdb ?SetCurrentInterpolateInfo@CEngineInternalPrimitiveBase@@SIXABVCEngineInterpolationInfo@@@Z (kit E4_CALLS_2; was CBlock112::StoreToGlobal_0143b8e0 on a made-up
//   112-byte struct). The static is ?CurrentInterpolationInfo@CEngineInternalPrimitiveBase@@0VCEngineInterpolationInfo@@A, 0x0143B8E0, defined by its initializer row 0x01224900.
// The catalog label C3DMeshFileBoneChunk::SetLocalizationMatrix was a propagated name.
#define FABLE_RETAIL_RENDERER_FRAME_INTERPOLATION_PASS32
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCURRENTINTERPOLATEINFO_INLINE
#include "engine/CEngineInterpolationInfo.h"
#include "engine/CEngineInternalPrimitiveBase.h"

namespace {   // Fidelity: scaffolding, not retail (emits the inline member's pick-any COMDAT, as its callers' copies; never called; the form of 0x008C3510)
typedef void (FABLE_FASTCALL *SetCurrentInterpolateInfoPtr)(const CEngineInterpolationInfo&);
SetCurrentInterpolateInfoPtr AddressOfSetCurrentInterpolateInfo() { return &CEngineInternalPrimitiveBase::SetCurrentInterpolateInfo; }
}
