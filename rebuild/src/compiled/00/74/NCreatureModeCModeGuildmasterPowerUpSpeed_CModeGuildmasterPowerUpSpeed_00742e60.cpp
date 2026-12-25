// NCreatureMode::CModeGuildmasterPowerUpSpeed::CModeGuildmasterPowerUpSpeed(CThing&) -- Initialize original power-up mode filter, timer and vectors.
// Leaf: ??0CModeGuildmasterPowerUpSpeed@NCreatureMode@@QAE@AAVCThing@@@Z
// Identity: proven original owner RTTI and constructor calls; base constructor00861e00, CRC004014a0.
// Layout: corrected original ModeBase28 ->StandBase104 hierarchy and all named members; original AnimFilterBase operator/Clone/dtor slots0/1/2 and real STLport vector/base/proxy. Supersedes earlier flattened BaseState model.
// Class (account C, 2026-12-24): the shared engine/NCreatureMode_CModeGuildmasterPowerUpShield.h in place of the local copies; the class table 0x01268624 has retail's 12 slots.
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CMODEGUILDMASTERPOWERUPSHIELD_PASS22_IMPLICIT_DTOR
#define FABLE_RETAIL_CMODEGUILDMASTERPOWERUPSPEED_IMPLICIT_DTOR
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "engine/ETCInterfaceType.h"
#include "engine/NCreatureMode_CModeGuildmasterPowerUpShield.h"
namespace NCreatureMode {
CModeGuildmasterPowerUpSpeed::CModeGuildmasterPowerUpSpeed(CThing& thing)
    : CModeStandBase(thing), Filter("POWER_UP"), Timer(0)
{
}
}
