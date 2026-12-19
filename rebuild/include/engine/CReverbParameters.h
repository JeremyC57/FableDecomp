#ifndef FABLE_ENGINE_CREVERBPARAMETERS_H
#define FABLE_ENGINE_CREVERBPARAMETERS_H
// CReverbParameters (Ego_r.pdb struct_layouts: 84 bytes, one member `float Parameters[21]`): the reverb block
// CAtmosProcess::ApplyReverbSettings hands CASoundManager::SetReverbParameters (slot 29).
#include "rebuild_abi.h"
class CReverbParameters {
public:
    float Parameters[21];                                                // +0x00
};
FABLE_STATIC_ASSERT(sizeof(CReverbParameters) == 84);
#endif
