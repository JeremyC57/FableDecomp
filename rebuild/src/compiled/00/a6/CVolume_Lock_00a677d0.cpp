// 00a677d0 CVolume::Lock
// Leaf: ?Lock@CVolume@@QAE?AVCVolumeLockedBox@@K@Z
// Flags:
// Re-port (2026-11-19): the local C3DExtentsI model (eight opaque bytes + Z) is replaced by the shared engine/C3DExtentsI.h (Ego_d.pdb class record: public base C2DExtentsI with X / Y, long Z at +8; the three FableWin.pdb constructors).
// Header port (HP4, 2026-11-29; the whole-set LNK2005 on ?Lock@CVolume@@QAE?AVCVolumeLockedBox@@K@Z, HP2 landing): the local D3D /
//   CVolumeLockedBox / CVolume models are replaced by the new engine/CVolume.h, and Lock is the header's noinline inline body
//   (FABLE_RETAIL_CVOLUME_LOCK_BODY), the same body its four TU-mates (0x00A67410's neighbours 0x00A67860, 0x00A67950, 0x00A67A20)
//   now see. This owner emits it as a pick-any COMDAT, like them, instead of a strong definition (GOTCHAS nf86 / nf88).
// Fidelity: scaffolding, not retail: an anonymous-namespace helper takes Lock's address so this object emits the out-of-line COMDAT.
//   Internal to this TU; never called.
#define FABLE_RETAIL_CVOLUME
#define FABLE_RETAIL_CVOLUME_LOCK_BODY
#include "engine/CVolume.h"
namespace {
CVolumeLockedBox (CVolume::* ReferenceLock())(unsigned long)
{
    return &CVolume::Lock;
}
}
