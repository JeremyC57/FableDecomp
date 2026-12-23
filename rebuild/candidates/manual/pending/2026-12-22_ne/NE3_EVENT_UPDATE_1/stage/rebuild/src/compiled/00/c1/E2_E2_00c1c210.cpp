// CAudioResources::SetReverbParameters(const LHA::CReverbParameters&) -- does nothing in the release build
// Leaf: ?SetReverbParameters@CAudioResources@@QAEXABVCReverbParameters@LHA@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1C210, 3 bytes: ret 4
// Evidence: two callers, both with the audio resources as `this`: CSoundEventManager::UpdateReverb 0x00C12040 passes the manager's reverb parameters (+0x82C),
//   CAudioResources::Init 0x00C1C220 passes the default block 0x012B3238.
// Descriptive name (libpk has no PDB or RTTI; three PDBs searched, type records included); basis in rebuild/oracles/descriptive_names.tsv.
#define FABLE_RETAIL_CAUDIORESOURCES_SETREVERBPARAMETERS
#include "libpk/CAudioResources.h"

void CAudioResources::SetReverbParameters(const LHA::CReverbParameters&)
{
}
