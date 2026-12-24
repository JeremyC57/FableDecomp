#ifndef FABLE_ENGINE_CSIMVOICE_H
#define FABLE_ENGINE_CSIMVOICE_H
#include "engine/CInitBaseClass.h"
#include "engine/CVectorMap.h"
#include "engine/EReactionSpeechType.h"

// Both original type streams record public Voices at +8 in the CInitBaseClass-derived type.
class CSimVoice : public CInitBaseClass {
public:
    CVectorMap<EReactionSpeechType, long> Voices;

#ifdef FABLE_RETAIL_CSIMVOICE_CTOR
    // Opt-in (rows 0x00455E39 and 0x00455E72): Ego_r.pdb / FableWin.pdb ??0CSimVoice@@QAE@XZ, out of line in Fable.exe.
    CSimVoice();                                             // 0x00455E39
#endif
    bool EntryExists(EReactionSpeechType type) const;
};

FABLE_STATIC_ASSERT(sizeof(CSimVoice) == 24);
#endif
