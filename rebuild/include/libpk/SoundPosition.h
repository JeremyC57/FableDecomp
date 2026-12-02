#ifndef FABLE_LIBPK_SOUND_POSITION_H
#define FABLE_LIBPK_SOUND_POSITION_H
#include "engine/CodaPositionApi.h"
#define FABLE_RETAIL_LISTENER_SPACE_SOURCE_PASS23
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_POSITIONAL_AUDIO_RESOURCES
#include "libpk/CSoundEventManager.h"
#include "libpk/CSoundEventGroup.h"
#include "libpk/PKCProtectionInstance.h"
#include "engine/C3DVector.h"
#include "engine/CMatrix3x4.h"

#include "libpk/CAudioResources.h"
extern PKCCriticalSection g_soundLock;                                   // 0x0143BAFC
C3DVector FABLE_FASTCALL SwapYZ(const C3DVector& pos);                       // 0x00C1BFB0 (landed)
void FABLE_FASTCALL InvertMatrix3x4(CMatrix3x4* out, const CMatrix3x4& m);   // 0x00C1D1C0 (landed)
#endif
