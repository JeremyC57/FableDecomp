S='/tmp/claude-0/s/912842151751/scratchpad'; R=S+'/lanes/CB2/r/C_HDRDECL_4/'
x=open(R+'e/0052ac10.cpp').read(); i=x.index('#define FABLE_RETAIL_CTHING\n'); j=x.index('#include "fable_string.h"')
D='#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_DEF_CLASS_BASE\n#define FABLE_RETAIL_CCLASS\n'+x[i:j].replace('#define FABLE_RETAIL_CTHINGBUILDING_CTOR\n','').replace('#define FABLE_RETAIL_CTHINGPHYSICAL_CTOR\n','').replace('#define FABLE_RETAIL_CTHINGGAMEOBJECT_CTOR\n','').replace('#define FABLE_RETAIL_CTHING_CLASSTYPE_CTOR\n','').replace('#define FABLE_RETAIL_CTHING_DTOR\n','').replace('#define FABLE_RETAIL_CTHING_OPERATORDELETE\n','').replace('#define FABLE_RETAIL_CTHING_OPERATORNEW\n','')
open(R+'e/0082d1d0.cpp','w').write(D+'''#define FABLE_RETAIL_CTHINGPHYSICAL_DEBUGDRAW_PASS24
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTH_PERCENTAGE
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CINITBASECLASS
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_CREATECHARACTER
#define FABLE_RETAIL_PLAYER_DEF_COPY_PASS33
#define FABLE_RETAIL_CPLAYERMANAGER
#include "fable_string.h"
#include "engine/CThingBuilding.h"
#include "engine/CThingDrawInformation.h"
#include "engine/CPlayerDef.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"

bool CThingBuilding::DrawGetThingDisplayInformation(CThingDrawInformation* info) const
{
    CRGBColour colour;
    const CPlayer& player = PeekPlayerManager().GetPlayer(PlayerNumber);
    if (player.IsValid() == true) {
        CDefPointer<const CPlayerDef> def(player.PlayerDef);
        colour = def->Colour;
    } else {
        colour = CRGBColour(0, 0, 0, 255);
    }
    float health = GetHealthPercentage();
    info->BarPercentage = health;
    if (health < 0.0f)
        info->BarPercentage = 0.0f;
    else if (health > 1.0f)
        info->BarPercentage = 1.0f;
    info->Colour = colour;
    info->BarOn = true;
    info->RelativeSize = 1.0f;
    return false;
}
''')
