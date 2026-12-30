// CAIStateGroupBase::AIAction_SpeakAISpeechToTarget(EAIActionRepeat repeat, CIntelligentPointer<CThingCreatureBase> speaker, CIntelligentPointer<const CThing> target, unsigned long speech, bool interrupt, long priority) -- forwards to the seven-argument AIAction_SpeakToTarget with a trailing `true`
// Leaf: ?AIAction_SpeakAISpeechToTarget@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@V?$CIntelligentPointer@VCThingCreatureBase@@@@V?$CIntelligentPointer@$$CBVCThing@@@@K_NJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009812C0, length 130 bytes, `ret 20h`.
// Callees: CAIStateGroupBase::AIAction_SpeakToTarget(...) @ 0x00980BD0 (thiscall, seven arguments),
// CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, ::GetPItem @ 0x00A01B50, ::SetPItem @ 0x00A01B90,
// ::~CBaseIntelligentPointer @ 0x00A01C10.
// Shape: arguments evaluated right to left -- the literal `true`, the three scalar arguments (two of them loaded
// before the prologue pushes), then the two by-value intelligent pointers copy-constructed in their argument slots
// (`sub esp,8 ; mov esi,esp`, inline family-44 copy constructor: base ctor, own vtable 0x01237F1C / 0x0123E7D8,
// SetPItem(other.GetPItem())), the repeat mode last. The callee-destroyed by-value parameters are released after
// the call through the base destructor (the CIntelligentPointer<T> classes declare none); the result rides in esi.
// The two rows 0x009812C0 / 0x00981EA0 are this same forwarder over two different seven-argument targets
// (0x009812C0 -> 0x00980BD0 AIAction_SpeakToTarget, 0x00981EA0 -> 0x00981350 AIAction_SpeakAISpeechToTarget). Parameter types from the manifest prototype; the 4-byte speech argument is modelled as an id.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#define FABLE_SIZE_DELETING_DTOR_ITEM CThingCreatureBase
#include "engine/CIntelligentPointer_SizeDeletingDtor.h"   // the deleting destructor 0x004D6915 is size-mode code
#include "engine/CAIStateGroupBase.h"

EAIActionReturn CAIStateGroupBase::AIAction_SpeakAISpeechToTarget(EAIActionRepeat repeat, CIntelligentPointer<CThingCreatureBase> speaker,
    CIntelligentPointer<const CThing> target, unsigned long speech, bool interrupt, long priority)
{
    return AIAction_SpeakToTarget(repeat, speaker, target, speech, interrupt, priority, true);
}
