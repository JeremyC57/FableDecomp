#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"                                // ~CCharString 0x0099EAE0
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"                  // ~CBaseIntelligentPointer 0x00A01C10
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"                              // vtable 0x0125BE0C; ~CTCBase 0x00686830
class CThingSoundEmitter;
class CTCSoundPlayer : public CTCBase {
public:
    CIntelligentPointer<CThingSoundEmitter> PAttachedEmitter;   // +0x0c
    CCharString VoiceName;                                  // +0x14
    CCharString ExtraTag;                                   // +0x18
    short       AnimCriteriaClipDistance;                   // +0x1c
    long        LastMaterialIndex;                          // +0x20
};

// Emission helper: destroying the object by name is what makes VC7.1 emit the out-of-line implicit ??1.
void DestroyOne(CTCSoundPlayer* object)
{
    object->CTCSoundPlayer::~CTCSoundPlayer();
}
