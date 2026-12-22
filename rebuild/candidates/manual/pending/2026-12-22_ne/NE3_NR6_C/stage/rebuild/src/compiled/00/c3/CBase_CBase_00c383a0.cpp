// LHA::CChannel::~CChannel() -- interface base destructor
// Leaf: ??1CChannel@LHA@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C383A0.
// Name: Ego_r.pdb and FableWin.pdb type records of LHA::CChannel: DeleteMe, SetGain(float, float), GetMixerConfiguration, ~CChannel in slot 3; class table 0x012B53A0 = three pure slots and
//   the deleting destructor 0x00C383B0.

#include "libpk/LHA_CChannel.h"

namespace {   // Fidelity: scaffolding, not retail (the smallest use of the inline destructor, so that this object emits it; never called)
void Destroy(LHA::CChannel* object) { object->LHA::CChannel::~CChannel(); }
}
