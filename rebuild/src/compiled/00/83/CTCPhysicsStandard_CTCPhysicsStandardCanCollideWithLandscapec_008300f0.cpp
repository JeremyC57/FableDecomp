// CThingAICreature::GetWaveWithInformation() const
// Leaf: ?GetWaveWithInformation@CThingAICreature@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008300F0: bit 4 of the byte at +0x1C8.
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_GETWAVEWITHINFORMATION_DECL
#include "fable_string.h"
#include "engine/CThingAICreature.h"

bool CThingAICreature::GetWaveWithInformation() const
{
    return WaveWithInformation;
}
