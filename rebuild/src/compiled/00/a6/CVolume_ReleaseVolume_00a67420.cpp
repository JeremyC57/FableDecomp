// CVolume::ReleaseVolume() -- release the held Direct3D volume (IUnknown::Release, slot 2) and clear the pointer
// Leaf: ?ReleaseVolume@CVolume@@IAEXXZ
// Header port (HP5, 2026-11-29; RHP4-4): the local CVolume model (an int pad and a hand-built function table) is replaced by
//   engine/CVolume.h (FABLE_RETAIL_CVOLUME, _LIFETIME: protected ReleaseVolume, PD3DVolume +4, IDirect3DVolume9 : IUnknown). Its body is
//   the header's inline FABLE_RETAIL_CVOLUME_RELEASEVOLUME_BODY, which the TU-mate 0x00A67770 expands and also emits (EQ here, pk): the
//   strong out-of-line definition this row had was the LNK2005 / LNK4006 against that copy. This row now emits the inline body
//   pick-any through the helper below (GOTCHAS nf86 / nf88: a never-instantiated derived class, as the member is protected).
#define FABLE_RETAIL_CVOLUME
#define FABLE_RETAIL_CVOLUME_LIFETIME
#define FABLE_RETAIL_CVOLUME_RELEASEVOLUME_BODY
#include "engine/CVolume.h"
namespace {
// Fidelity: scaffolding, not retail: takes the address of the protected inline CVolume::ReleaseVolume so this object emits it out of
// line as a pick-any COMDAT (retail 0x00A67420 is that out-of-line copy). Never instantiated; internal to this TU; never called.
class ReleaseVolumeReference : public CVolume {
public:
    static void (CVolume::* Get())();
};
void (CVolume::* ReleaseVolumeReference::Get())()
{
    return &ReleaseVolumeReference::ReleaseVolume;
}
}
// Naming (NF494, 2026-11-29): self ?ReleaseVolume@CVolume@@QAEXXZ -> ?ReleaseVolume@CVolume@@IAEXXZ (protected in both PDB sets; NF492: bracket Unlock .. Swizzle, extent IN lib_volume).
