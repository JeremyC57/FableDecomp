#ifndef FABLE_ENGINE_CSIMVOICE_H
#define FABLE_ENGINE_CSIMVOICE_H
#include "engine/CInitBaseClass.h"
#include "engine/CVectorMap.h"
#include "engine/EReactionSpeechType.h"

// Both original type streams record public Voices at +8 in the CInitBaseClass-derived type.
class CSimVoice : public CInitBaseClass {
public:
    CVectorMap<EReactionSpeechType, long> Voices;

    bool EntryExists(EReactionSpeechType type) const;
};

FABLE_STATIC_ASSERT(sizeof(CSimVoice) == 24);
#endif
