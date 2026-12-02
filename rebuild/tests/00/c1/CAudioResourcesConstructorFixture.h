#ifndef FABLE_TEST_AUDIO_RESOURCES_CONSTRUCTOR_H
#define FABLE_TEST_AUDIO_RESOURCES_CONSTRUCTOR_H
#include "libpk/CAudioResources.h"
inline CAudioResources::CAudioResources(void* owner, void* stream)
    : PManager(static_cast<CSoundEventManager*>(owner)), m_pStream(stream) {}
inline void CAudioResources::Tick() {}
#endif
