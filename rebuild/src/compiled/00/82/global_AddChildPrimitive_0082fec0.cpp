// Leaf: ?PeekPLoudestDetectableSound@CThingAICreature@@QBEPBVCThingGameObject@@XZ
// CThingAICreature::PeekPLoudestDetectableSound() const -- the loudest sound source the creature can detect: none in retail (always null).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0082FEC0, 3 bytes: `xor eax,eax ; ret`.
// Name (CX1, link-first group 1): Ego_r.pdb 0x00536CA0 + FableWin.pdb 0x01D759A0
//   ?PeekPLoudestDetectableSound@CThingAICreature@@QBEPBVCThingGameObject@@XZ; the retail run DrawIsDisplayingInformation 0x0082FE90, this row,
//   GetMaxRunningSpeed 0x0082FED0, GetMaxSprintingSpeed 0x0082FF60 is the Ego_r run 0x00536C70 .. 0x00536D50 (two members between them in
//   Ego_r are inline in retail). Callers: the guard state group 0x00911630 and the minion curiosity state group 0x00933AA0, both through
//   the brain's creature.
#define FABLE_RETAIL_CTHINGAICREATURE_VSLOTS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_MESSAGERANGE
#define FABLE_RETAIL_CTHINGAICREATURE_PEEKPLOUDESTDETECTABLESOUND
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CDefPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CThingAICreature.h"
#include "engine/CMessageEventFilter_CanBeHeard.h"

const CThingGameObject* CThingAICreature::PeekPLoudestDetectableSound() const
{
    return 0;
}
