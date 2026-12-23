// NParticleEngine::CPSCBase::AddToBoundingSphere(C3DBoundingSphere&, const float, CParticleSystem&, const CParticleUpdateParameters<unsigned long, unsigned long>&)
//   -- a component without an extent of its own adds nothing: false
// Leaf: ?AddToBoundingSphere@CPSCBase@NParticleEngine@@UAE_NAAVC3DBoundingSphere@@MAAVCParticleSystem@2@ABV?$CParticleUpdateParameters@KK@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF2A30, `xor al,al ; ret 10h`. Slot 19 of CPSCBase's vftable 0x0129F3F4 and of the six component tables that
//   do not override it; the spelling is in Ego_r.pdb (0x00AB5D10) and FableWin.pdb (0x02F10290).
#include "engine/CPSCBase.h"

namespace NParticleEngine {
bool CPSCBase::AddToBoundingSphere(C3DBoundingSphere&, const float, CParticleSystem&, const CParticleUpdateParameters<unsigned long, unsigned long>&)
{
    return false;
}
}
